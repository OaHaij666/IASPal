// Native Verlet predictor for the IAS rigid-frame strip solver. Lua still
// owns the shared constraint schedule and the particle buffers it uses.
#include "strip_kernels.hpp"
#include "chain_kernels.hpp"
#include "../solver.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <new>
#include <vector>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

double number(lua_State *lua, int table, int index) {
    lua_rawgeti(lua, table, index);
    const double value = lua_tonumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

double field(lua_State *lua, int table, const char *key) {
    lua_getfield(lua, table, key);
    const double value = lua_tonumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

bool flag(lua_State *lua, int table, const char *key) {
    lua_getfield(lua, table, key);
    const bool value = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return value;
}

Vec vector(lua_State *lua, int table, int index) {
    table = lua_absindex(lua, table);
    return {number(lua, table, index), number(lua, table, index + 1), number(lua, table, index + 2)};
}

Quat rotation(lua_State *lua, int table) {
    const auto v = vector(lua, table, 4);
    return {v.x, v.y, v.z, number(lua, table, 7)};
}

void setNumber(lua_State *lua, int table, int index, double value) {
    lua_pushnumber(lua, value);
    lua_rawseti(lua, table, index);
}

void setVector(lua_State *lua, int table, int index, Vec value) {
    table = lua_absindex(lua, table);
    setNumber(lua, table, index, value.x);
    setNumber(lua, table, index + 1, value.y);
    setNumber(lua, table, index + 2, value.z);
}

Vec direction(Vec value, Vec fallback) {
    const double squared = value.squared();
    return squared < 1.e-14 ? fallback : value * (1 / std::sqrt(squared));
}

Quat swing(Vec from, Vec to) {
    const double w = 1 + from.x * to.x + from.y * to.y + from.z * to.z;
    auto axis = from.cross(to);
    if (w < 1.e-7) {
        axis = direction(std::abs(from.x) < .8 ? Vec{0, from.z, -from.y} : Vec{-from.z, 0, from.x}, {0, 0, 1});
        return {axis.x, axis.y, axis.z, 0};
    }
    const double factor = 1 / std::sqrt(axis.squared() + w * w);
    axis = axis * factor;
    return {axis.x, axis.y, axis.z, w * factor};
}

struct Segment {
    lua_Integer node;
    double length, stiffness, damping, cosine, sine;
    Vec direction, axis;
    Pose rest;
    bool authoredAxis;
};

struct Strip {
    std::vector<Segment> segments;
    Vec force;
    bool bend;
};

constexpr const char *stripType = "IASPal.StripKernel";

struct Frame {
    Vec position;
    std::array<Vec, 3> basis;

    Vec rotate(Vec p) const {
        return {basis[0].dot(p), basis[1].dot(p), basis[2].dot(p)};
    }
};

Frame readFrame(lua_State *lua, const char *key) {
    lua_getfield(lua, 1, key);
    const Frame frame{vector(lua, -1, 1), {vector(lua, -1, 8), vector(lua, -1, 11), vector(lua, -1, 14)}};
    lua_pop(lua, 1);
    return frame;
}

Vec fitCone(Vec point, Vec parent, Vec axis, double length, double cosine, double sine) {
    auto candidate = direction(point - parent, axis);
    if (cosine > -1) {
        double cos = axis.dot(candidate);
        if (cos < cosine || cosine > 1) {
            cos = std::clamp(cos, -1., 1.);
            auto tangent = candidate - axis * cos;
            const double distance = tangent.squared();
            candidate = distance < 1.e-14 ? axis :
                axis * cosine + tangent * (1 / std::sqrt(distance)) * sine;
        }
    }
    return parent + candidate * length;
}

struct StaticContact {
    Vec start, axis, low, high;
    double reciprocal, radius, radiusSquared;
    bool plane, inside;

    Vec project(Vec point, Vec fallback) const {
        if (!(point.x > low.x && point.x < high.x &&
              point.z > low.z && point.z < high.z &&
              point.y > low.y && point.y < high.y))
            return point;
        auto delta = point - start;
        if (plane) {
            const double push = radius - delta.dot(axis);
            return push > 0 ? point + axis * push : point;
        }
        delta = delta - axis * std::clamp(delta.dot(axis) * reciprocal, 0., 1.);
        const double squared = delta.squared();
        if ((inside && squared > radiusSquared) || (!inside && squared < radiusSquared))
            return point - delta + direction(delta, fallback) * radius;
        return point;
    }
};

StaticContact readContact(lua_State *lua, int entry) {
    lua_rawgeti(lua, entry, 1);
    const int collider = lua_gettop(lua);
    const StaticContact result{vector(lua, collider, 1), vector(lua, collider, 4),
                              vector(lua, collider, 10), vector(lua, collider, 13),
                              number(lua, collider, 7), number(lua, entry, 2), number(lua, entry, 3),
                              number(lua, collider, 9) == 2, flag(lua, entry, "inside")};
    lua_pop(lua, 1);
    return result;
}

Vec projectStaticContacts(lua_State *lua, int row, Vec p, Vec parent, Vec axis, int budget,
                          double length, double cosine, double sine, int joint = 0, int oriented = 0) {
    lua_getfield(lua, row, "contacts");
    const int contacts = lua_gettop(lua);
    const auto count = lua_rawlen(lua, contacts);
    // Keep short masks on the stack. Larger ones retain authored list order.
    constexpr std::size_t shortMask = 8;
    std::array<StaticContact, shortMask> local;
    std::vector<StaticContact> extra;
    auto *mask = local.data();
    if (count > shortMask) {
        extra.resize(count);
        mask = extra.data();
    }
    for (std::size_t i = 0; i < count; ++i) {
        lua_rawgeti(lua, contacts, i + 1);
        mask[i] = readContact(lua, lua_gettop(lua));
        lua_pop(lua, 1);
    }
    lua_pop(lua, 1);
    if (count == 0)
        return p;
    for (int iteration = 0; iteration < budget; ++iteration) {
        auto projected = p;
        for (std::size_t i = 0; i < count; ++i)
            projected = mask[i].project(projected, axis);
        const auto d = projected - p;
        if (std::abs(d.x) + std::abs(d.y) + std::abs(d.z) < 1.e-6)
            break;
        const auto fitted = oriented ? fitOrientedPosition(lua, joint, oriented, projected, parent, axis, length) :
                                       fitCone(projected, parent, axis, length, cosine, sine);
        if (fitted == p)
            break;
        p = fitted;
    }
    return p;
}

int staticContacts(lua_State *lua) {
    const Vec point{lua_tonumber(lua, 2), lua_tonumber(lua, 3), lua_tonumber(lua, 4)};
    const Vec parent{lua_tonumber(lua, 5), lua_tonumber(lua, 6), lua_tonumber(lua, 7)};
    const Vec axis{lua_tonumber(lua, 8), lua_tonumber(lua, 9), lua_tonumber(lua, 10)};
    const int budget = static_cast<int>(lua_tointeger(lua, 11));
    lua_getfield(lua, 1, "joint");
    const int joint = lua_gettop(lua);
    lua_getfield(lua, 1, "axis");
    const int oriented = lua_toboolean(lua, -1) ? lua_gettop(lua) : 0;
    Vec projected;
    try {
        projected = projectStaticContacts(lua, 1, point, parent, axis, budget,
            field(lua, 1, "len"), number(lua, joint, 4), number(lua, joint, 5), joint, oriented);
    } catch (const std::bad_alloc &) {
        return luaL_error(lua, "allocating static contact mask");
    }
    lua_pushnumber(lua, projected.x);
    lua_pushnumber(lua, projected.y);
    lua_pushnumber(lua, projected.z);
    return 3;
}

int bindStaticContacts(lua_State *lua) {
    lua_pushcfunction(lua, staticContacts);
    return 1;
}

void publish(lua_State *lua, const Segment &joint, Vec position, Quat turn) {
    lua_rawgeti(lua, 2, joint.node);
    const int row = lua_gettop(lua);
    setVector(lua, -1, 1, position);
    const auto q = turn * joint.rest.q;
    setVector(lua, -1, 4, {q.x, q.y, q.z});
    setNumber(lua, row, 7, q.w);
    lua_pop(lua, 1);
}

int integrate(lua_State *lua) {
    const auto &strip = *static_cast<const Strip *>(lua_touserdata(lua, lua_upvalueindex(1)));
    const int states = lua_upvalueindex(2);
    const bool output = lua_toboolean(lua, 2);
    const auto a = readFrame(lua, "a");
    const auto b = readFrame(lua, "b");
    lua_getfield(lua, 1, "inv");
    const auto force = rotation(lua, lua_gettop(lua)).rotate(strip.force);
    lua_pop(lua, 1);
    Vec parent, previousParent;
    Quat bend;
    for (std::size_t n = 0; n < strip.segments.size(); ++n) {
        const auto &joint = strip.segments[n];
        lua_rawgeti(lua, states, n + 2);
        const int row = lua_gettop(lua);
        const auto x = vector(lua, row, 1);
        auto axis = bend.rotate(joint.direction);
        const auto rest = joint.rest.p;
        const auto goal = strip.bend ? previousParent + axis * joint.length : rest;
        const double d = joint.damping;
        auto p = a.rotate(x * (2 - d) - rest * d) +
            (a.position * 2 - b.position - b.rotate(vector(lua, row, 4))) * (1 - d) + rest * d + force;
        p = p + (goal - p) * joint.stiffness;
        previousParent = a.rotate(x);
        setVector(lua, row, 4, x);
        if (joint.authoredAxis)
            axis = direction(bend.rotate(joint.axis), joint.direction);
        p = fitCone(p, parent, axis, joint.length, joint.cosine, joint.sine);
        setVector(lua, row, 1, p);
        lua_pop(lua, 1);
        const bool last = n + 1 == strip.segments.size();
        if ((strip.bend && !last) || (output && n != 0)) {
            const auto turn = swing(joint.direction, direction(p - parent, joint.direction));
            if (strip.bend && !last)
                bend = turn;
            if (output && n != 0)
                publish(lua, strip.segments[n - 1], parent, turn);
        }
        if (output && last)
            publish(lua, joint, p, {});
        parent = p;
    }
    return 0;
}

int closeStrip(lua_State *lua) {
    static_cast<Strip *>(lua_touserdata(lua, 1))->~Strip();
    return 0;
}

int bindStrip(lua_State *lua) {
    const auto count = lua_rawlen(lua, 1);
    for (std::size_t n = 2; n <= count; ++n) {
        lua_rawgeti(lua, 1, n);
        lua_getfield(lua, -1, "contacts");
        const bool hasContacts = lua_rawlen(lua, -1) != 0;
        lua_pop(lua, 2);
        // The predictor is independent only until a static contact mask
        // participates. That variant still runs the authored projection.
        if (hasContacts)
            return 0;
    }
    auto *strip = new (lua_newuserdatauv(lua, sizeof(Strip), 0)) Strip{};
    luaL_setmetatable(lua, stripType);
    lua_getfield(lua, 1, "chain");
    lua_getfield(lua, -1, "bend");
    strip->bend = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    lua_getfield(lua, -1, "force");
    strip->force = vector(lua, -1, 1);
    lua_pop(lua, 2);
    for (std::size_t n = 2; n <= count; ++n) {
        lua_rawgeti(lua, 1, n);
        const int row = lua_gettop(lua);
        lua_getfield(lua, row, "joint");
        const int joint = lua_gettop(lua);
        lua_getfield(lua, row, "rest");
        const int rest = lua_gettop(lua);
        lua_getfield(lua, row, "rx");
        const bool authored = lua_toboolean(lua, -1);
        lua_pop(lua, 1);
        strip->segments.push_back({
            static_cast<lua_Integer>(field(lua, row, "node")), field(lua, row, "len"),
            number(lua, joint, 2), number(lua, joint, 3), number(lua, joint, 4), number(lua, joint, 5),
            {field(lua, row, "ux"), field(lua, row, "uy"), field(lua, row, "uz")},
            {field(lua, row, "rx"), field(lua, row, "ry"), field(lua, row, "rz")},
            {vector(lua, rest, 1), rotation(lua, rest)}, authored});
        lua_pop(lua, 3);
    }
    lua_pushvalue(lua, 1);
    lua_pushcclosure(lua, integrate, 2);
    return 1;
}

} // namespace

void installStripKernels(lua_State *lua) {
    luaL_newmetatable(lua, stripType);
    lua_pushcfunction(lua, closeStrip);
    lua_setfield(lua, -2, "__gc");
    lua_pop(lua, 1);
    lua_pushcfunction(lua, bindStrip);
    lua_setglobal(lua, "IASPalBindStripKernel");
    lua_pushcfunction(lua, bindStaticContacts);
    lua_setglobal(lua, "IASPalBindStaticContacts");
}

} // namespace ias::game
