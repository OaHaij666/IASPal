#include "tail_kernels.hpp"

#include "../solver.h"

#include <algorithm>
#include <cmath>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

double numberAt(lua_State* lua, int row, int field)
{
    lua_rawgeti(lua, row, field);
    const auto value = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

double numberField(lua_State* lua, int row, const char* field)
{
    lua_getfield(lua, row, field);
    const auto value = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

int tableField(lua_State* lua, int row, const char* field)
{
    lua_getfield(lua, row, field);
    return lua_gettop(lua);
}

Vec readVector(lua_State* lua, int row)
{
    return {numberAt(lua, row, 1), numberAt(lua, row, 2), numberAt(lua, row, 3)};
}

void writeVector(lua_State* lua, int row, Vec value)
{
    int field = 1;
    for (double component : {value.x, value.y, value.z}) {
        lua_pushnumber(lua, component);
        lua_rawseti(lua, row, field++);
    }
}

Vec direction(Vec value, Vec fallback)
{
    const auto squared = value.squared();
    return squared < 1.e-14 ? fallback : value * (1 / std::sqrt(squared));
}

} // namespace

double pushContactEdge(lua_State* lua, int first, int second, double t, Vec normal, double depth, bool moveParent)
{
    if (depth <= 1.e-7)
        return 0;
    const auto frame = tableField(lua, second, "animation");
    const auto length = numberField(lua, lua_toboolean(lua, frame) ? frame : second, "length");
    lua_pop(lua, 1);
    if (!moveParent) {
        if (t*t < 1.e-12)
            return 0;
        const Vec a = readVector(lua, first);
        const Vec delta = readVector(lua, second) - a;
        const auto along = delta.dot(normal);
        Vec tangent = delta - normal * along;
        // Intersect the contact plane with the tip's sphere of reach.
        const auto height = std::min(length, std::max(-length, along + depth/t));
        const auto side = std::sqrt(std::max(0., length*length - height*height));
        const auto squared = tangent.squared();
        if (squared > 1.e-16*length*length) {
            tangent = tangent * (1 / std::sqrt(squared));
        } else if (std::abs(normal.x) < .8) {
            tangent = direction({0, normal.z, -normal.y}, {0, 0, 1});
        } else {
            tangent = direction({-normal.z, 0, normal.x}, {0, 1, 0});
        }
        const Vec offset = normal * height + tangent * side;
        writeVector(lua, second, a + offset);
        const Vec correction = offset - delta;
        return std::max({std::abs(correction.x), std::abs(correction.y), std::abs(correction.z)});
    }

    // Write the parent before reading the tip. They are normally distinct,
    // but shared Lua rows must observe the preceding write in the same order.
    if (t == 0 || t == 1) {
        const auto point = t == 0 ? first : second;
        const auto correction = std::min(depth, length);
        writeVector(lua, point, readVector(lua, point) + normal * correction);
        return correction;
    }
    const auto wa = 1 - t;
    const auto scale = std::min(depth/(wa*wa + t*t), length/std::max(wa, t));
    const auto da = wa * scale;
    const auto db = t * scale;
    writeVector(lua, first, readVector(lua, first) + normal * da);
    writeVector(lua, second, readVector(lua, second) + normal * db);
    return std::max(da, db);
}

namespace {

int pushEdge(lua_State* lua)
{
    const auto depth = luaL_checknumber(lua, 7);
    if (depth <= 1.e-7) {
        lua_pushinteger(lua, 0);
        return 1;
    }
    const auto t = luaL_checknumber(lua, 3);
    const Vec normal{luaL_checknumber(lua, 4), luaL_checknumber(lua, 5), luaL_checknumber(lua, 6)};
    lua_pushnumber(lua, pushContactEdge(lua, 1, 2, t, normal, depth, lua_toboolean(lua, 8)));
    return 1;
}

struct Clearance {
    double gap;
    Vec normal;
};

Clearance tailParticleGap(Vec a, Vec b, Vec s, double radius)
{
    const Vec axis = b - a;
    const Vec offset = s - a;
    const auto squared = axis.squared();
    const auto t = squared > 1.e-14 ? std::min(1., std::max(0., offset.dot(axis)/squared)) : 0.;
    const Vec toParticle = offset - axis * t;
    const auto distance = std::sqrt(toParticle.squared());
    if (distance < 1.e-10) return {-radius, {}};
    return {distance - radius, {toParticle.x/distance, toParticle.y/distance, toParticle.z/distance}};
}

bool nearbyParticle(Vec a, Vec b, Vec s, Vec oldA, Vec oldB, Vec oldS, double radius, double pad)
{
    const auto axis = [&](double lo, double hi, double p, double q, double t, double old) {
        // Keep radius and padding as distinct operations at both bounds.
        const auto lower = std::min({lo, hi, p, q}) - radius - pad;
        const auto upper = std::max({lo, hi, p, q}) + radius + pad;
        return !(std::min(t, old) > upper || std::max(t, old) < lower);
    };
    return axis(oldA.x, oldB.x, a.x, b.x, s.x, oldS.x) &&
        axis(oldA.y, oldB.y, a.y, b.y, s.y, oldS.y) &&
        axis(oldA.z, oldB.z, a.z, b.z, s.z, oldS.z);
}

int validTailParticles(lua_State* lua)
{
    luaL_checktype(lua, 1, LUA_TTABLE);
    const auto pad = luaL_checknumber(lua, 3);
    luaL_checktype(lua, 4, LUA_TFUNCTION);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, 1));
    for (lua_Integer i = 1; i <= count; ++i) {
        lua_rawgeti(lua, 1, i);
        const auto row = lua_gettop(lua);
        const auto newA = tableField(lua, row, "newA");
        const auto newB = tableField(lua, row, "newB");
        const auto target = tableField(lua, row, "target");
        lua_getfield(lua, row, "needsFrame");
        const auto needsFrame = lua_toboolean(lua, -1);
        lua_pop(lua, 1);
        if (needsFrame) {
            // Body and earlier receiver checks share these endpoint rows.
            // Call the same endpoint kernel once before checking this receiver.
            lua_pushvalue(lua, 4);
            lua_getfield(lua, row, "bar");
            lua_pushvalue(lua, 2);
            lua_pushvalue(lua, newA);
            lua_pushvalue(lua, newB);
            lua_call(lua, 4, 0);
        }
        const auto oldA = tableField(lua, row, "oldA");
        const auto oldB = tableField(lua, row, "oldB");
        const auto oldTarget = tableField(lua, row, "oldTarget");
        const auto oa = readVector(lua, oldA);
        const auto ob = readVector(lua, oldB);
        const auto a = readVector(lua, newA);
        const auto b = readVector(lua, newB);
        const auto s = readVector(lua, target);
        const auto os = readVector(lua, oldTarget);
        const auto radius = numberField(lua, row, "radius");
        if (nearbyParticle(a, b, s, oa, ob, os, radius, pad)) {
            lua_getfield(lua, row, "gap");
            double old;
            if (lua_toboolean(lua, -1)) {
                old = luaL_checknumber(lua, -1);
            } else {
                old = std::min(pad, tailParticleGap(oa, ob, os, radius).gap);
                lua_pushnumber(lua, old);
                lua_setfield(lua, row, "gap");
            }
            const auto [gap, normal] = tailParticleGap(a, b, s, radius);
            if (gap < old - 1.e-7 ||
                std::min((os - oa).dot(normal), (os - ob).dot(normal)) - radius < old - 1.e-7) {
                lua_pushboolean(lua, false);
                return 1;
            }
        }
        lua_settop(lua, 4);
    }
    lua_pushboolean(lua, true);
    return 1;
}

bool flag(lua_State* lua, int row, const char* field)
{
    const bool value = lua_toboolean(lua, tableField(lua, row, field));
    lua_pop(lua, 1);
    return value;
}

void clear(lua_State* lua, int row, const char* field)
{
    lua_pushnil(lua);
    lua_setfield(lua, row, field);
}

int entry(lua_State* lua, int row, lua_Integer id)
{
    lua_rawgeti(lua, row, id);
    return lua_gettop(lua);
}

void copyPoint(lua_State* lua, int to, int from)
{
    for (int axis = 1; axis <= 3; ++axis) {
        lua_rawgeti(lua, from, axis);
        lua_rawseti(lua, to, axis);
    }
}

int targets(lua_State* lua, int states)
{
    if (lua_toboolean(lua, tableField(lua, states, "garmentFrames")))
        return lua_gettop(lua);
    lua_pop(lua, 1);
    if (!lua_toboolean(lua, tableField(lua, states, "branch"))) {
        lua_pop(lua, 1);
        lua_pushvalue(lua, 2);
    }
    return lua_gettop(lua);
}

int target(lua_State* lua, int table, int particle)
{
    tableField(lua, particle, "node");
    lua_gettable(lua, table);
    return lua_gettop(lua);
}

double tailLength(lua_State* lua, int node)
{
    const int animation = tableField(lua, node, "animation");
    lua_getfield(lua, lua_toboolean(lua, animation) ? animation : node, "length");
    const double length = lua_tonumber(lua, -1);
    lua_pop(lua, 2);
    return length;
}

bool trial(lua_State* lua, int site, int b, int c, int oldB, int oldC, Vec goal, double fraction)
{
    const double first = tailLength(lua, b);
    const double second = tailLength(lua, c);
    if (first < 1.e-7 || second < 1.e-7)
        return false;
    const Vec base = readVector(lua, tableField(lua, site, "a"));
    lua_pop(lua, 1);
    const Vec last = readVector(lua, oldC);
    Vec axis = last + (goal - last) * fraction - base;
    double distance = std::sqrt(axis.squared());
    if (distance < 1.e-7)
        return false;
    axis = {axis.x / distance, axis.y / distance, axis.z / distance};
    distance = std::max(1.e-7, std::max(std::abs(first - second), std::min(first + second, distance)));
    const double height = std::min(first, std::max(-first,
        (first * first - second * second + distance * distance) / (2 * distance)));
    const double radius = std::sqrt(std::max(0., first * first - height * height));
    Vec tangent = readVector(lua, oldB) - base;
    tangent = tangent - axis * tangent.dot(axis);
    double norm = std::sqrt(tangent.squared());
    if (norm < 1.e-9) {
        tangent = std::abs(axis.x) < .8 ? Vec{0, axis.z, -axis.y} : Vec{-axis.z, 0, axis.x};
        norm = std::sqrt(tangent.squared());
    }
    writeVector(lua, b, base + axis * height + tangent * (radius / norm));
    writeVector(lua, c, base + axis * distance);
    return true;
}

bool validTrial(lua_State* lua, int which, int rows)
{
    lua_pushvalue(lua, lua_upvalueindex(which));
    if (which == 1)
        lua_pushvalue(lua, 1);
    lua_pushvalue(lua, rows);
    lua_pushvalue(lua, 3);
    lua_pushnumber(lua, .01);
    lua_call(lua, which == 1 ? 4 : 3, 1);
    const bool valid = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return valid;
}

int recoverTails(lua_State* lua)
{
    luaL_checkstack(lua, 28, "IAS tail recovery");
    lua_settop(lua, 4);
    const double dt = luaL_checknumber(lua, 4);
    const int data = tableField(lua, 1, "tails");
    if (!lua_toboolean(lua, data))
        return 0;
    const int sites = tableField(lua, data, "sites");
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, sites));
    bool active = false;
    for (lua_Integer i = 1; i <= count; ++i) {
        const int site = entry(lua, sites, i);
        const int states = tableField(lua, site, "states");
        bool attempt = false;
        if (flag(lua, states, "lastTailContact")) {
            const int c = tableField(lua, site, "c");
            const int frames = targets(lua, states);
            const Vec goal = readVector(lua, target(lua, frames, c));
            attempt = (readVector(lua, c) - goal).squared() > 1.e-6;
            if (attempt) {
                const int oldB = tableField(lua, site, "oldB");
                copyPoint(lua, oldB, tableField(lua, site, "b"));
                copyPoint(lua, tableField(lua, site, "oldC"), c);
                active = true;
            }
        }
        lua_pushboolean(lua, attempt);
        lua_setfield(lua, site, "try");
        lua_settop(lua, sites);
    }
    if (!active) {
        clear(lua, data, "applied");
        return 0;
    }

    const int checks = tableField(lua, data, "checks");
    const int particles = tableField(lua, data, "particles");
    for (lua_Integer i = 1, n = lua_rawlen(lua, checks); i <= n; ++i) {
        const int row = entry(lua, checks, i);
        if (!flag(lua, row, "bar")) {
            const int oldA = tableField(lua, row, "oldA");
            copyPoint(lua, oldA, tableField(lua, row, "newA"));
            const int oldB = tableField(lua, row, "oldB");
            copyPoint(lua, oldB, tableField(lua, row, "newB"));
        }
        const int gaps = tableField(lua, row, "gaps");
        const int bodies = tableField(lua, row, "bodies");
        for (lua_Integer j = 1, n = lua_rawlen(lua, bodies); j <= n; ++j) {
            lua_rawgeti(lua, bodies, j);
            lua_pushnil(lua);
            lua_rawset(lua, gaps);
        }
        lua_settop(lua, particles);
    }
    for (lua_Integer i = 1, n = lua_rawlen(lua, particles); i <= n; ++i) {
        const int row = entry(lua, particles, i);
        const int old = tableField(lua, row, "oldTarget");
        copyPoint(lua, old, tableField(lua, row, "target"));
        clear(lua, row, "gap");
        lua_settop(lua, particles);
    }

    const double applied = lua_tonumber(lua, tableField(lua, data, "applied"));
    lua_pop(lua, 1);
    double fraction = std::min(1., applied + 2.5 * dt);
    bool accepted = false;
    for (int attempt = 0; attempt < 7; ++attempt) {
        for (lua_Integer i = 1; i <= count; ++i) {
            const int site = entry(lua, sites, i);
            if (flag(lua, site, "try")) {
                const int states = tableField(lua, site, "states");
                const int frames = targets(lua, states);
                const int b = tableField(lua, site, "b");
                const int c = tableField(lua, site, "c");
                const int oldB = tableField(lua, site, "oldB");
                const int oldC = tableField(lua, site, "oldC");
                const Vec goal = readVector(lua, target(lua, frames, c));
                if (!trial(lua, site, b, c, oldB, oldC, goal, fraction * numberField(lua, site, "fade"))) {
                    copyPoint(lua, b, oldB);
                    copyPoint(lua, c, oldC);
                }
                lua_pushvalue(lua, lua_upvalueindex(3));
                tableField(lua, site, "ch");
                lua_pushvalue(lua, states);
                lua_pushvalue(lua, frames);
                lua_pushvalue(lua, 3);
                lua_pushinteger(lua, static_cast<lua_Integer>(lua_rawlen(lua, states)) - 1);
                lua_pushboolean(lua, true);
                lua_call(lua, 6, 0);
            }
            lua_settop(lua, particles);
        }
        if (validTrial(lua, 1, checks) && validTrial(lua, 2, particles)) {
            accepted = true;
            break;
        }
        fraction *= .5;
    }
    for (lua_Integer i = 1; i <= count; ++i) {
        const int site = entry(lua, sites, i);
        if (flag(lua, site, "try")) {
            for (const char* key : {"b", "c"}) {
                const int particle = tableField(lua, site, key);
                if (accepted) {
                    lua_getfield(lua, particle, "revision");
                    const auto revision = luaL_checkinteger(lua, -1);
                    lua_pop(lua, 1);
                    lua_pushinteger(lua, revision + 1);
                    lua_setfield(lua, particle, "revision");
                } else {
                    copyPoint(lua, particle, tableField(lua, site, *key == 'b' ? "oldB" : "oldC"));
                    lua_pop(lua, 1);
                }
                lua_pop(lua, 1);
            }
            const int states = tableField(lua, site, "states");
            if (accepted || flag(lua, states, "groupFrames")) {
                lua_pushvalue(lua, lua_upvalueindex(4));
                tableField(lua, site, "ch");
                lua_pushvalue(lua, states);
                lua_pushvalue(lua, 2);
                lua_pushvalue(lua, 3);
                lua_call(lua, 4, 0);
            }
        }
        lua_settop(lua, particles);
    }
    lua_pushnumber(lua, accepted ? fraction : 0);
    lua_setfield(lua, data, "applied");
    if (accepted) {
        const int moving = tableField(lua, data, "moving");
        for (lua_Integer i = 1, n = lua_rawlen(lua, moving); i <= n; ++i) {
            const int item = entry(lua, moving, i);
            const int bar = tableField(lua, item, "bar");
            const int a = tableField(lua, bar, "lastA");
            copyPoint(lua, a, tableField(lua, item, "newA"));
            const int b = tableField(lua, bar, "lastB");
            copyPoint(lua, b, tableField(lua, item, "newB"));
            lua_settop(lua, moving);
        }
    }
    return 0;
}

int bindRecovery(lua_State* lua)
{
    for (int i = 1; i <= 4; ++i)
        luaL_checktype(lua, i, LUA_TFUNCTION);
    lua_settop(lua, 4);
    lua_pushcclosure(lua, recoverTails, 4);
    return 1;
}

} // namespace

void installTailKernels(lua_State* lua)
{
    static const luaL_Reg kernels[] = {
        {"pushEdge", pushEdge},
        {"validTailParticles", validTailParticles},
        {"bindRecovery", bindRecovery},
        {nullptr, nullptr}
    };
    luaL_newlib(lua, kernels);
    lua_setglobal(lua, "IASPalTailKernels");
}

} // namespace ias::game
