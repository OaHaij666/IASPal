#include "chain_kernels.hpp"
#include "broadphase_kernels.hpp"

#include "../solver.h"

#include <algorithm>
#include <cmath>
#include <string_view>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

constexpr double edgeEpsilon = 1e-7;
constexpr double edgeSquaredEpsilon = 1e-14;
constexpr double pi = 3.141592653589793238462643383279502884;

struct Fields {
    const char* x;
    const char* y;
    const char* z;
};

constexpr Fields referenceFields{"rx", "ry", "rz"};
constexpr Fields animatedFields{"ux", "uy", "uz"};
constexpr Fields historyFields{"fitX", "fitY", "fitZ"};

int index(lua_State* lua, int table, lua_Integer field) {
    lua_rawgeti(lua, table, field);
    return lua_gettop(lua);
}

int field(lua_State* lua, int table, const char* name) {
    lua_getfield(lua, table, name);
    return lua_gettop(lua);
}

double numericIndex(lua_State* lua, int table, lua_Integer key) {
    lua_rawgeti(lua, table, key);
    const double value = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

double numericField(lua_State* lua, int table, const char* key) {
    lua_getfield(lua, table, key);
    const double value = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

bool flag(lua_State* lua, int table, const char* key) {
    lua_getfield(lua, table, key);
    const bool value = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return value;
}

int animation(lua_State* lua, int row) {
    const int frame = field(lua, row, "animation");
    if (lua_toboolean(lua, frame)) return frame;
    lua_pop(lua, 1);
    return row;
}

Vec position(lua_State* lua, int table) {
    return {numericIndex(lua, table, 1), numericIndex(lua, table, 2), numericIndex(lua, table, 3)};
}

Vec vector(lua_State* lua, int table, Fields names) {
    return {numericField(lua, table, names.x), numericField(lua, table, names.y),
            numericField(lua, table, names.z)};
}

void setPosition(lua_State* lua, int row, Vec value, int first = 1) {
    lua_pushnumber(lua, value.x);
    lua_rawseti(lua, row, first);
    lua_pushnumber(lua, value.y);
    lua_rawseti(lua, row, first + 1);
    lua_pushnumber(lua, value.z);
    lua_rawseti(lua, row, first + 2);
}

void setVector(lua_State* lua, int row, Fields names, Vec value) {
    lua_pushnumber(lua, value.x);
    lua_setfield(lua, row, names.x);
    lua_pushnumber(lua, value.y);
    lua_setfield(lua, row, names.y);
    lua_pushnumber(lua, value.z);
    lua_setfield(lua, row, names.z);
}

void revise(lua_State* lua, int row) {
    lua_getfield(lua, row, "revision");
    lua_pushinteger(lua, 1);
    lua_arith(lua, LUA_OPADD);
    lua_setfield(lua, row, "revision");
}

bool needsAnotherFit(lua_State* lua, int row, Vec current) {
    lua_getfield(lua, row, "fitX");
    if (!lua_toboolean(lua, -1)) {
        lua_pop(lua, 1);
        return true;
    }
    const double priorX = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return std::abs(current.x - priorX) + std::abs(current.y - numericField(lua, row, "fitY")) +
               std::abs(current.z - numericField(lua, row, "fitZ")) > edgeEpsilon;
}

Vec direction(Vec value, Vec fallback) {
    const double squared = value.squared();
    return squared < edgeSquaredEpsilon ? fallback : value * (1 / std::sqrt(squared));
}

Vec unit(Vec value, Vec fallback) {
    const double length = std::sqrt(value.squared());
    return length > edgeEpsilon ? value * (1 / length) : fallback;
}

Vec orthogonal(Vec value) {
    const Vec reference = std::abs(value.x) < .8 ? Vec{1, 0, 0} : Vec{0, 1, 0};
    return unit(value.cross(reference), {0, 0, 1});
}

Vec planar(Vec value, Vec normal) {
    return value - normal * value.dot(normal);
}

double clamp(double value, double lower, double upper) {
    return std::max(lower, std::min(value, upper));
}

Quat swing(Vec animated, Vec fitted) {
    const double w = 1 + animated.x*fitted.x + animated.y*fitted.y + animated.z*fitted.z;
    if (w < 1e-7) {
        const Vec perpendicular = std::abs(animated.x) < .8 ?
            Vec{0, animated.z, -animated.y} : Vec{-animated.z, 0, animated.x};
        const Vec axis = direction(perpendicular, {0, 0, 1});
        return {axis.x, axis.y, axis.z, 0};
    }
    const Vec cross = animated.cross(fitted);
    const double inverse = 1 / std::sqrt(cross.squared() + w*w);
    return {cross.x*inverse, cross.y*inverse, cross.z*inverse, w*inverse};
}

Vec bentReference(Vec animated, Vec fitted, Vec reference) {
    const double w = 1 + animated.x*fitted.x + animated.y*fitted.y + animated.z*fitted.z;
    if (w < 1e-7) return swing(animated, fitted).rotate(reference);
    // Both terms in the swing product share the same squared quaternion norm.
    const Vec axis = animated.cross(fitted);
    const Vec across = axis.cross(reference);
    const double scale = 2 / (axis.squared() + w*w);
    return {reference.x + scale*(w*across.x + axis.y*across.z - axis.z*across.y),
            reference.y + scale*(w*across.y + axis.z*across.x - axis.x*across.z),
            reference.z + scale*(w*across.z + axis.x*across.y - axis.y*across.x)};
}

Vec limitCone(Vec reference, Vec fitted, double dot, double cosine, double sine) {
    if (dot < -1) dot = -1;
    else if (dot > 1) dot = 1;
    const Vec tangent = fitted - reference*dot;
    const double squared = tangent.squared();
    if (squared < edgeSquaredEpsilon) return reference;
    return reference*cosine + (tangent * (1 / std::sqrt(squared)))*sine;
}

Vec coneDirection(Vec reference, Vec fitted, double dot, double cosine, double sine) {
    if (cosine == 1 && sine == 0) return reference;
    return limitCone(reference, fitted, dot, cosine, sine);
}

Vec orientedLimit(lua_State* lua, int joint, Vec desired, Vec candidate, Vec axis) {
    lua_rawgeti(lua, joint, 11);
    const auto* kind = lua_tostring(lua, -1);
    const bool hinge = kind && std::string_view(kind) == "HINGE";
    lua_pop(lua, 1);
    axis = unit(axis, {1, 0, 0});
    if (hinge) {
        desired = unit(planar(desired, axis), orthogonal(axis));
        candidate = unit(planar(candidate, axis), desired);
        const double limit = numericIndex(lua, joint, 12);
        const double angle = clamp(std::atan2(axis.dot(desired.cross(candidate)), desired.dot(candidate)),
                                   -limit, limit);
        return desired*std::cos(angle) + axis.cross(desired)*std::sin(angle);
    }

    const double cosine = clamp(desired.dot(candidate), -1, 1);
    const Vec tangent = unit(planar(axis, desired), orthogonal(desired));
    const Vec radial = unit(planar(candidate, desired), tangent);
    const double directions[]{radial.dot(tangent), radial.dot(desired.cross(tangent))};
    double denominator = 0;
    for (int i = 0; i < 2; ++i) {
        if (std::abs(directions[i]) <= 1e-6) continue;
        const double limit = numericIndex(lua, joint, 12 + i);
        if (limit <= 1e-6) return desired;
        denominator += std::pow(directions[i] / limit, 2);
    }
    const double limit = denominator > 0 ? std::min(pi, 1 / std::sqrt(denominator)) : pi;
    if (std::acos(cosine) <= limit) return candidate;
    return desired*std::cos(limit) + radial*std::sin(limit);
}

void setAxis(lua_State* lua, int row, Vec axis) {
    int target = field(lua, row, "axis");
    if (!lua_toboolean(lua, target)) {
        lua_pop(lua, 1);
        lua_createtable(lua, 3, 0);
        target = lua_gettop(lua);
        lua_pushvalue(lua, target);
        lua_setfield(lua, row, "axis");
    }
    setPosition(lua, target, axis);
    lua_pop(lua, 1);
}

int fitChain(lua_State* lua) {
    luaL_checktype(lua, 1, LUA_TTABLE);
    luaL_checktype(lua, 2, LUA_TTABLE);
    const lua_Integer first = luaL_checkinteger(lua, 3);
    const bool check = lua_toboolean(lua, 4);
    const bool returnNil = lua_isnoneornil(lua, 4);
    const bool bent = flag(lua, 1, "bend");
    const bool keepHistory = flag(lua, 2, "keepFitHistory");
    bool lengthsOnly = flag(lua, 2, "lengthProjection");
    const int joints = field(lua, 1, "j");
    Vec parent = position(lua, index(lua, 2, first - 1));
    Vec previousDirection;
    double previousLength = 0;
    bool unchanged = check;
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, 2));
    for (lua_Integer n = first; n <= count; ++n) {
        lua_settop(lua, joints);
        const int row = index(lua, 2, n);
        const int frame = animation(lua, row);
        const Vec before = position(lua, row);
        Vec candidate = before - parent;
        const double squared = candidate.squared();
        const double length = numericField(lua, frame, "length");
        if (squared < edgeSquaredEpsilon) lengthsOnly = false;
        if (lengthsOnly || squared >= edgeSquaredEpsilon)
            candidate = candidate * (1 / std::sqrt(squared));
        if (!lengthsOnly) {
            const int joint = index(lua, joints, n);
            const double cosine = numericIndex(lua, joint, 4);
            lua_getfield(lua, frame, "ax");
            const bool hasAxis = lua_toboolean(lua, -1);
            const double axisX = hasAxis ? luaL_checknumber(lua, -1) : 0;
            lua_pop(lua, 1);
            if (squared < edgeSquaredEpsilon || hasAxis || cosine > -1) {
                Vec reference = vector(lua, frame, referenceFields);
                Quat turn;
                if (bent && n > 2) {
                    const int saved = lua_gettop(lua);
                    const int parentRow = index(lua, 2, n - 1);
                    const Vec animated = vector(lua, animation(lua, parentRow), animatedFields);
                    if (n == first) {
                        const Vec grandparent = position(lua, index(lua, 2, n - 2));
                        previousDirection = direction(parent - grandparent, animated);
                    } else if (previousLength < edgeEpsilon) previousDirection = animated;
                    lua_settop(lua, saved);
                    if (hasAxis) {
                        turn = swing(animated, previousDirection);
                        reference = turn.rotate(reference);
                    } else reference = bentReference(animated, previousDirection, reference);
                }
                if (squared < edgeSquaredEpsilon) candidate = reference;
                if (hasAxis) {
                    Vec axis{axisX, numericField(lua, frame, "ay"), numericField(lua, frame, "az")};
                    if (bent && n > 2) axis = turn.rotate(axis);
                    setAxis(lua, row, axis);
                    candidate = orientedLimit(lua, joint, reference, candidate, axis);
                } else {
                    const double dot = reference.dot(candidate);
                    if (dot < cosine && cosine > -1)
                        candidate = coneDirection(reference, candidate, dot, cosine, numericIndex(lua, joint, 5));
                }
            }
        }
        parent = parent + candidate*length;
        if (!(before == parent)) revise(lua, row);
        if (unchanged && (!lengthsOnly || keepHistory) && needsAnotherFit(lua, row, parent)) unchanged = false;
        setPosition(lua, row, parent);
        if (keepHistory) setVector(lua, row, historyFields, parent);
        previousDirection = candidate;
        previousLength = length;
    }
    if (returnNil) lua_pushnil(lua);
    else lua_pushboolean(lua, check && !unchanged);
    return 1;
}

int fitContactCone(lua_State* lua) {
    luaL_checktype(lua, 1, LUA_TTABLE);
    luaL_checktype(lua, 2, LUA_TTABLE);
    const lua_Integer n = luaL_checkinteger(lua, 3);
    const Vec normal{luaL_checknumber(lua, 4), luaL_checknumber(lua, 5), luaL_checknumber(lua, 6)};
    const int joints = field(lua, 1, "j");
    const int joint = index(lua, joints, n);
    const double cosine = numericIndex(lua, joint, 4);
    if (cosine <= -1) return 0;
    const int parent = index(lua, 2, n - 1);
    const int child = index(lua, 2, n);
    const int frame = animation(lua, child);
    const double length = numericField(lua, frame, "length");
    if (length < edgeEpsilon || flag(lua, frame, "ax")) return 0;

    const Vec anchor = position(lua, parent);
    Vec reference = vector(lua, frame, referenceFields);
    if (flag(lua, 1, "bend") && n > 2) {
        const Vec grandparent = position(lua, index(lua, 2, n - 2));
        const Vec animated = vector(lua, animation(lua, parent), animatedFields);
        reference = bentReference(animated, direction(anchor - grandparent, animated), reference);
    }
    const Vec edge = position(lua, child) - anchor;
    const Vec fitted{edge.x / length, edge.y / length, edge.z / length};
    const double dot = fitted.dot(reference);
    if (dot >= cosine) return 0;

    const double sine = numericIndex(lua, joint, 5);
    const double height = fitted.dot(normal);
    Vec rim = coneDirection(reference, fitted, dot, cosine, sine);
    const double c = reference.dot(normal);
    const double squared = 1 - c*c;
    if (rim.dot(normal) < height && squared > 1e-12) {
        const double perp = 1 / std::sqrt(squared);
        const Vec basis = (normal - reference*c)*perp;
        const double along = std::min(sine, std::max(-sine, (height - c*cosine)*perp));
        double side = std::sqrt(std::max(0., sine*sine - along*along));
        const Vec across = reference.cross(basis);
        if (fitted.dot(across) < 0) side = -side;
        rim = reference*cosine + basis*along + across*side;
    }
    setPosition(lua, child, anchor + rim*length);
    return 0;
}

double optionalNumber(lua_State* lua, int row, const char* name, double fallback) {
    lua_getfield(lua, row, name);
    const double number = lua_toboolean(lua, -1) ? luaL_checknumber(lua, -1) : fallback;
    lua_pop(lua, 1);
    return number;
}

Vec stripAxis(lua_State* lua, lua_Integer n, int row, int rigid, bool bent) {
    const Vec rest = vector(lua, row, animatedFields);
    Vec reference{optionalNumber(lua, row, "rx", rest.x), optionalNumber(lua, row, "ry", rest.y),
                  optionalNumber(lua, row, "rz", rest.z)};
    if (n > 2 && bent) {
        const int saved = lua_gettop(lua);
        const int previous = index(lua, 1, n - 1);
        const int grandparent = index(lua, 1, n - 2);
        const Vec animated = vector(lua, previous, animatedFields);
        const Vec fitted = direction(position(lua, previous) - position(lua, grandparent), animated);
        const Quat turn = swing(animated, fitted);
        setPosition(lua, rigid, {turn.x, turn.y, turn.z}, 4);
        lua_pushnumber(lua, turn.w);
        lua_rawseti(lua, rigid, 7);
        reference = turn.rotate(reference);
        lua_settop(lua, saved);
    }
    return direction(reference, rest);
}

Vec projectStripContacts(lua_State* lua, int row, Vec point, Vec parent, Vec axis, int budget) {
    lua_pushvalue(lua, lua_upvalueindex(1));
    lua_pushvalue(lua, row);
    for (const auto value : {point, parent, axis}) {
        lua_pushnumber(lua, value.x);
        lua_pushnumber(lua, value.y);
        lua_pushnumber(lua, value.z);
    }
    lua_pushinteger(lua, budget);
    lua_call(lua, 11, 3);
    const Vec projected{luaL_checknumber(lua, -3), luaL_checknumber(lua, -2), luaL_checknumber(lua, -1)};
    lua_pop(lua, 3);
    return projected;
}

int fitStrip(lua_State* lua) {
    luaL_checktype(lua, 1, LUA_TTABLE);
    luaL_checktype(lua, 2, LUA_TTABLE);
    const auto budget = static_cast<int>(luaL_checkinteger(lua, 3));
    luaL_checkstack(lua, 32, "fitting a local strip");
    const int chain = field(lua, 1, "chain");
    const bool bent = flag(lua, chain, "bend");
    const int rigid = field(lua, 2, "rigid");
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, 1));
    Vec parent;
    for (lua_Integer n = 2; n <= count; ++n) {
        const int row = index(lua, 1, n);
        const int joint = field(lua, row, "joint");
        const double cosine = numericIndex(lua, joint, 4);
        const double length = numericField(lua, row, "len");
        const Vec offset = position(lua, row) - parent;
        const double squared = offset.squared();
        const bool hasConstraint = squared < edgeSquaredEpsilon || cosine > -1;
        Vec projected, reference;
        if (hasConstraint) {
            reference = stripAxis(lua, n, row, rigid, bent);
            Vec fitted = direction(offset, reference);
            const double dot = reference.dot(fitted);
            if (cosine > -1 && (dot < cosine || cosine > 1))
                fitted = limitCone(reference, fitted, dot, cosine, numericIndex(lua, joint, 5));
            projected = parent + fitted*length;
        } else {
            projected = parent + offset*(length / std::sqrt(squared));
        }
        const int contacts = field(lua, row, "contacts");
        if (lua_rawlen(lua, contacts) > 0) {
            if (!hasConstraint) reference = vector(lua, row, animatedFields);
            projected = projectStripContacts(lua, row, projected, parent, reference, budget);
        }
        setPosition(lua, row, projected);
        parent = projected;
        lua_settop(lua, rigid);
    }
    return 0;
}

int bindFitStrip(lua_State* lua) {
    luaL_checktype(lua, 1, LUA_TFUNCTION);
    lua_pushvalue(lua, 1);
    lua_pushcclosure(lua, fitStrip, 1);
    return 1;
}

Vec indexedVector(lua_State* lua, int row, lua_Integer first) {
    return {numericIndex(lua, row, first), numericIndex(lua, row, first + 1),
            numericIndex(lua, row, first + 2)};
}

Quat rotation(lua_State* lua, int row) {
    const Vec v = indexedVector(lua, row, 4);
    return {v.x, v.y, v.z, numericIndex(lua, row, 7)};
}

void setRotation(lua_State* lua, int row, Quat q) {
    setPosition(lua, row, {q.x, q.y, q.z}, 4);
    lua_pushnumber(lua, q.w);
    lua_rawseti(lua, row, 7);
}

void setNumber(lua_State* lua, int row, const char* key, double number) {
    lua_pushnumber(lua, number);
    lua_setfield(lua, row, key);
}

lua_Integer id(lua_State* lua, int row, const char* key) {
    lua_getfield(lua, row, key);
    const auto value = luaL_checkinteger(lua, -1);
    lua_pop(lua, 1);
    return value;
}

lua_Integer jointNode(lua_State* lua, int joint) {
    lua_rawgeti(lua, joint, 1);
    lua_rawgeti(lua, -1, 1);
    const auto value = luaL_checkinteger(lua, -1);
    lua_pop(lua, 2);
    return value;
}

bool indexFlag(lua_State* lua, int row, lua_Integer key) {
    lua_rawgeti(lua, row, key);
    const bool value = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return value;
}

int poseRow(lua_State* lua, int poses, lua_Integer node) {
    // A guided target inherits unmodified poses from its input table.
    lua_geti(lua, poses, node);
    return lua_gettop(lua);
}

Pose readPose(lua_State* lua, int poses, lua_Integer node) {
    const int row = poseRow(lua, poses, node);
    const Pose value{position(lua, row), rotation(lua, row)};
    lua_pop(lua, 1);
    return value;
}

void writePose(lua_State* lua, int row, const Pose& pose) {
    setPosition(lua, row, pose.p);
    setRotation(lua, row, pose.q);
}

void publishPose(lua_State* lua, int out, lua_Integer node, Vec point, Quat turn, Quat source) {
    writePose(lua, poseRow(lua, out, node), {point, turn * source});
    lua_pop(lua, 1);
}

void publishChainFallback(lua_State* lua, int chain, int states, int poses, int output) {
    const int top = lua_gettop(lua);
    const int joints = field(lua, chain, "j");
    const bool rootSwing = flag(lua, chain, "root_swing");
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, states));
    for (lua_Integer n = rootSwing ? 1 : 2; n <= count; ++n) {
        const int joint = index(lua, joints, n);
        const int ids = index(lua, joint, 1);
        const auto node = jointNode(lua, joint);
        const Vec point = position(lua, index(lua, states, n));
        lua_pop(lua, 1);
        const Pose target = readPose(lua, poses, node);
        Quat turn;
        const lua_Integer neighbor = n < count ? n + 1 : rootSwing ? n - 1 : 0;
        if (neighbor != 0) {
            const auto next = jointNode(lua, index(lua, joints, neighbor));
            lua_pop(lua, 1);
            const Vec current = position(lua, index(lua, states, neighbor));
            lua_pop(lua, 1);
            const Vec reference = direction(readPose(lua, poses, next).p - target.p, {0, 0, 1});
            turn = swing(reference, direction(current - point, reference));
        }
        for (lua_Integer i = 1;; ++i) {
            lua_rawgeti(lua, ids, i);
            if (lua_isnil(lua, -1)) break;
            const auto alias = luaL_checkinteger(lua, -1);
            lua_pop(lua, 1);
            const Pose source = readPose(lua, poses, alias);
            publishPose(lua, output, alias, source.p + point - target.p, turn, source.q);
        }
        lua_settop(lua, joints);
    }
    lua_settop(lua, top);
}

Vec fitOrdinaryCone(lua_State* lua, int joint, Vec point, Vec parent, Vec reference, double length) {
    Vec candidate = direction(point - parent, reference);
    const double cosine = numericIndex(lua, joint, 4);
    if (cosine > -1) {
        const double dot = reference.dot(candidate);
        if (dot < cosine || cosine > 1)
            candidate = limitCone(reference, candidate, dot, cosine, numericIndex(lua, joint, 5));
    }
    return parent + candidate * length;
}

bool hasContacts(lua_State* lua, int row) {
    lua_getfield(lua, row, "contacts");
    const bool any = lua_rawlen(lua, -1) > 0;
    lua_pop(lua, 1);
    return any;
}

struct Hinge {
    Vec axis, reference, tangent;
};

Hinge setHinge(lua_State* lua, int row, Vec axis, Vec reference) {
    double length = std::sqrt(axis.squared());
    axis = length <= edgeEpsilon ? Vec{1, 0, 0} : axis * (1 / length);
    Vec along = planar(reference, axis);
    length = std::sqrt(along.squared());
    if (length <= edgeEpsilon) {
        along = std::abs(axis.x) < .8 ? Vec{0, axis.z, -axis.y} : Vec{-axis.z, 0, axis.x};
        length = std::sqrt(along.squared());
    }
    along = along * (1 / length);
    const Vec tangent = axis.cross(along);
    setVector(lua, row, {"x", "y", "z"}, axis);
    setVector(lua, row, {"a", "b", "c"}, along);
    setVector(lua, row, {"u", "v", "w"}, tangent);
    return {axis, along, tangent};
}

Vec fitHinge(const Hinge& hinge, Vec candidate, double limit) {
    Vec radial = planar(candidate, hinge.axis);
    const double length = std::sqrt(radial.squared());
    if (length <= edgeEpsilon) return hinge.reference;
    radial = radial * (1 / length);
    const double angle = clamp(std::atan2(hinge.axis.dot(hinge.reference.cross(radial)),
                                          hinge.reference.dot(radial)), -limit, limit);
    return hinge.reference * std::cos(angle) + hinge.tangent * std::sin(angle);
}

struct MotionWeights {
    double damping, spring, retain, acceleration;
};

MotionWeights motionWeights(lua_State* lua, int joint, double ratio, double lastRatio, bool fractional) {
    const double damping = numericIndex(lua, joint, 3);
    const double spring = numericIndex(lua, joint, 2);
    MotionWeights weights{damping, spring, 1 - damping, 1};
    if (fractional) {
        weights.acceleration = ratio * ratio;
        weights.damping = 1 - std::pow(clamp(weights.retain, 0, 1), ratio);
        weights.retain = (1 - weights.damping) * std::min(2., ratio / lastRatio);
        weights.spring = 1 - std::pow(clamp(1 - spring, 0, 1), weights.acceleration);
    }
    return weights;
}

Vec velocity(lua_State* lua, int row, Vec current, Vec target, Vec force, MotionWeights weights) {
    const Vec old = indexedVector(lua, row, 4);
    const Vec last = indexedVector(lua, row, 7);
    return current + (current - old) * weights.retain + (target - last) * weights.damping +
           force * weights.acceleration;
}

int fitSwing(lua_State* lua) {
    luaL_checkstack(lua, 32, "fitting a swing chain");
    const bool predict = lua_toboolean(lua, 3);
    const bool output = lua_toboolean(lua, 4);
    const bool independent = flag(lua, 1, "independent");
    const int chain = field(lua, 1, "chain");
    const int states = field(lua, 1, "states");
    const int rigid = field(lua, 1, "rotation");
    const bool bent = flag(lua, chain, "bend");
    const bool fractional = predict && (flag(lua, states, "timeRatio") || flag(lua, states, "lastRatio"));
    const double ratio = fractional ? optionalNumber(lua, states, "timeRatio", 1) : 1;
    const double lastRatio = fractional ? optionalNumber(lua, states, "lastRatio", 1) : 1;
    const Vec force = predict ? position(lua, field(lua, chain, "force")) : Vec{};
    const int root = index(lua, states, 1);
    lua_Integer parentId = id(lua, root, "node");
    Pose previous = readPose(lua, 2, parentId);
    const Vec rootPoint = previous.p;
    const Vec oldRoot = position(lua, root);
    Vec parent = rootPoint;
    Vec previousParticle = oldRoot;
    setPosition(lua, root, parent);
    if (independent) {
        setPosition(lua, index(lua, 1, 1), parent);
        lua_pop(lua, 1);
    }
    Quat turn;
    setRotation(lua, rigid, turn);
    const int base = lua_gettop(lua);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, states));
    for (lua_Integer n = 2; n <= count; ++n) {
        const int row = index(lua, states, n);
        const int joint = field(lua, row, "joint");
        const auto node = id(lua, row, "node");
        const Pose target = readPose(lua, 2, node);
        const Vec current = position(lua, row);
        Vec point = current;
        Vec animated;
        double length;
        if (predict) {
            const Vec offset = target.p - previous.p;
            const double squared = offset.squared();
            length = std::sqrt(squared);
            animated = squared < edgeSquaredEpsilon ? Vec{0, 0, 1} : offset * (1 / length);
            setNumber(lua, row, "len", length);
            setVector(lua, row, animatedFields, animated);
            if (indexFlag(lua, joint, 8))
                setVector(lua, row, referenceFields, previous.q.rotate(indexedVector(lua, joint, 8)));
            const auto weights = motionWeights(lua, joint, ratio, lastRatio, fractional);
            point = velocity(lua, row, current, target.p, force, weights);
            setPosition(lua, row, current, 4);
            setPosition(lua, row, target.p, 7);
            Vec goal = target.p;
            if (bent) {
                const Vec reference = n > 2 ? turn.rotate(animated) : animated;
                goal = previousParticle + rootPoint - oldRoot + reference * length;
                previousParticle = current;
            }
            point = point + (goal - point) * weights.spring;
        } else {
            animated = vector(lua, row, animatedFields);
            length = numericField(lua, row, "len");
        }
        Vec reference = animated;
        if (!flag(lua, row, "rx")) {
            if (n > 2 && bent) reference = turn.rotate(reference);
        } else {
            reference = vector(lua, row, referenceFields);
            if (n > 2 && bent) reference = direction(turn.rotate(reference), animated);
            else if (predict) {
                reference = direction(reference, animated);
                setVector(lua, row, referenceFields, reference);
            }
        }
        point = fitOrdinaryCone(lua, joint, point, parent, reference, length);
        if (hasContacts(lua, row)) point = projectStripContacts(lua, row, point, parent, reference, 8);
        setPosition(lua, row, point);
        if (independent) setPosition(lua, index(lua, 1, n), point);
        if (output || (bent && n < count)) {
            const Quat swingTo = swing(animated, direction(point - parent, animated));
            if (bent) {
                turn = swingTo;
                setRotation(lua, rigid, turn);
            }
            if (output) {
                publishPose(lua, 4, parentId, parent, swingTo, previous.q);
                if (n == count) {
                    if (swingTo.w == 0 || length < edgeEpsilon)
                        publishChainFallback(lua, chain, states, 2, 4);
                    else publishPose(lua, 4, node, point, swingTo, target.q);
                }
            }
        }
        previous = target;
        parentId = node;
        parent = point;
        lua_settop(lua, base);
    }
    return 0;
}

int predictLeaf(lua_State* lua) {
    luaL_checkstack(lua, 32, "predicting a leaf joint");
    const int chain = field(lua, 1, "chain");
    const int states = field(lua, 1, "states");
    const int root = index(lua, states, 1);
    const int row = index(lua, states, 2);
    const int joint = field(lua, row, "joint");
    const auto rootId = id(lua, root, "node");
    const auto node = id(lua, row, "node");
    const Pose base = readPose(lua, 2, rootId);
    const Pose target = readPose(lua, 2, node);
    const Vec offset = target.p - base.p;
    const double length = std::sqrt(offset.squared());
    const Vec animated = length < edgeEpsilon ? Vec{0, 0, 1} : offset * (1 / length);
    const Vec force = position(lua, field(lua, chain, "force"));
    const Vec current = position(lua, row);
    const auto weights = motionWeights(lua, joint, 1, 1, false);
    Vec point = velocity(lua, row, current, target.p, force, weights);
    setPosition(lua, row, current, 4);
    setPosition(lua, row, target.p, 7);
    Vec goal = target.p;
    if (flag(lua, chain, "bend")) {
        const Vec oldRoot = position(lua, root);
        goal = oldRoot + base.p - oldRoot + animated * length;
    }
    setPosition(lua, root, base.p);
    const Vec reference = direction(base.q.rotate(indexedVector(lua, joint, 8)), animated);
    point = fitOrdinaryCone(lua, joint, point + (goal - point) * weights.spring, base.p, reference, length);
    if (hasContacts(lua, row)) {
        setNumber(lua, row, "len", length);
        point = projectStripContacts(lua, row, point, base.p, reference, 8);
    }
    setPosition(lua, row, point);
    if (lua_toboolean(lua, 3)) {
        const Quat turn = swing(animated, direction(point - base.p, animated));
        if (turn.w == 0 || length < edgeEpsilon)
            publishChainFallback(lua, chain, states, 2, 3);
        else {
            publishPose(lua, 3, rootId, base.p, turn, base.q);
            publishPose(lua, 3, node, point, turn, target.q);
        }
    }
    return 0;
}

bool samePose(lua_State* lua, int row, int source) {
    for (int i = 1; i <= 7; ++i) {
        lua_rawgeti(lua, row, i);
        lua_rawgeti(lua, source, i);
        const bool same = lua_rawequal(lua, -1, -2);
        lua_pop(lua, 2);
        if (!same) return false;
    }
    return true;
}

int attachedPoses(lua_State* lua, lua_Integer attach, bool project) {
    const auto src = readPose(lua, 2, attach);
    const int destination = poseRow(lua, 3, attach);
    const int mount = field(lua, 1, "mount");
    const int branch = field(lua, 1, "branch");
    if (project && samePose(lua, mount, destination)) return branch;
    const Pose dst{position(lua, destination), rotation(lua, destination)};
    const Quat delta = dst.q * src.q.inverse();
    setRotation(lua, field(lua, 1, "delta"), delta);
    lua_pop(lua, 1);
    lua_pushnil(lua);
    while (lua_next(lua, branch)) {
        const auto node = luaL_checkinteger(lua, -2);
        const Pose source = readPose(lua, 2, node);
        writePose(lua, lua_gettop(lua), {dst.p + delta.rotate(source.p - src.p), delta * source.q});
        lua_pop(lua, 1);
    }
    // Copy Lua values themselves so the cached mount comparison retains type.
    for (int i = 1; i <= 7; ++i) {
        lua_rawgeti(lua, destination, i);
        lua_rawseti(lua, mount, i);
    }
    return branch;
}

void clearEdgeCache(lua_State* lua, int edge) {
    for (const auto* key : {"inputX", "dx", "count"}) {
        lua_pushnil(lua);
        lua_setfield(lua, edge, key);
    }
}

int fitWorld(lua_State* lua) {
    luaL_checkstack(lua, 32, "fitting a world chain");
    const bool project = lua_toboolean(lua, 4);
    const int chain = field(lua, 1, "chain");
    const int states = field(lua, 1, "states");
    const int rigid = field(lua, 1, "rotation");
    const int joints = field(lua, chain, "j");
    const bool bent = flag(lua, chain, "bend");
    const bool rootSwing = flag(lua, chain, "root_swing");
    const bool publish = flag(lua, 1, "publish");
    const bool emit = publish && rootSwing;
    const int poses = flag(lua, chain, "attach") ? attachedPoses(lua, id(lua, chain, "attach"), project) : 2;
    const auto rootId = jointNode(lua, index(lua, joints, 1));
    Pose previous = readPose(lua, poses, rootId);
    Vec rootPoint = previous.p;
    if (!rootSwing) {
        const int base = poseRow(lua, 3, rootId);
        if (lua_toboolean(lua, base) && indexFlag(lua, base, 1)) rootPoint = position(lua, base);
        lua_pop(lua, 1);
    }
    const int root = index(lua, states, 1);
    const Vec oldRoot = position(lua, root);
    Vec parent = rootPoint;
    Vec previousParticle = oldRoot;
    setPosition(lua, root, rootPoint);
    setPosition(lua, root, rootPoint, 4);
    setPosition(lua, root, previous.p, 7);
    setPosition(lua, index(lua, 1, 1), rootPoint);
    lua_pushinteger(lua, 2);
    lua_setfield(lua, 1, "first");
    Quat turn;
    setRotation(lua, rigid, turn);
    const Vec force = project ? Vec{} : position(lua, field(lua, chain, "force"));
    const int base = lua_gettop(lua);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, 1));
    lua_Integer parentId = rootId;
    for (lua_Integer n = 2; n <= count; ++n) {
        const int edge = index(lua, 1, n);
        const int row = field(lua, edge, "k");
        const int joint = field(lua, edge, "joint");
        const auto node = jointNode(lua, joint);
        const Pose target = readPose(lua, poses, node);
        const Vec offset = target.p - previous.p;
        const double length = std::sqrt(offset.squared());
        const Vec animated = direction(offset, {0, 0, 1});
        setNumber(lua, edge, "length", length);
        setNumber(lua, edge, "len", length);
        setVector(lua, edge, animatedFields, animated);
        clearEdgeCache(lua, edge);
        Vec reference = bent && n > 2 ? turn.rotate(animated) : animated;
        const Vec current = position(lua, row);
        Vec point = current;
        if (!project) {
            const auto weights = motionWeights(lua, joint, 1, 1, false);
            point = velocity(lua, row, current, target.p, force, weights);
            setPosition(lua, row, current, 4);
            Vec goal = target.p;
            if (bent) {
                goal = previousParticle + rootPoint - oldRoot + reference * length;
                previousParticle = current;
            }
            point = point + (goal - point) * weights.spring;
        }
        setPosition(lua, row, target.p, 7);
        if (indexFlag(lua, joint, 8)) {
            const Vec authored = previous.q.rotate(indexedVector(lua, joint, 8));
            setVector(lua, edge, referenceFields, authored);
            reference = direction(turn.rotate(authored), animated);
        }
        const int axis = field(lua, edge, "axis");
        if (lua_toboolean(lua, axis)) {
            const Vec authored = previous.q.rotate(indexedVector(lua, joint, 14));
            setVector(lua, edge, {"ax", "ay", "az"}, authored);
            const Vec normal = turn.rotate(authored);
            setPosition(lua, axis, normal);
            const Vec candidate = direction(point - parent, reference);
            const Vec fitted = flag(lua, axis, "hinge") ?
                fitHinge(setHinge(lua, axis, normal, reference), candidate, numericIndex(lua, joint, 12)) :
                orientedLimit(lua, joint, reference, candidate, normal);
            point = parent + fitted * length;
        } else point = fitOrdinaryCone(lua, joint, point, parent, reference, length);
        if (!flag(lua, edge, "noContacts"))
            point = projectStripContacts(lua, edge, point, parent, reference, 8);
        setPosition(lua, edge, point);
        setPosition(lua, row, point);
        if (emit || (bent && n < count)) {
            const Quat swingTo = swing(animated, direction(point - parent, animated));
            if (bent) {
                turn = swingTo;
                setRotation(lua, rigid, turn);
            }
            if (emit) {
                publishPose(lua, 3, parentId, previous.p + parent - previous.p, swingTo, previous.q);
                if (n == count) {
                    if (swingTo.w == 0 || length < edgeEpsilon)
                        publishChainFallback(lua, chain, states, poses, 3);
                    else publishPose(lua, 3, node, target.p + point - target.p, swingTo, target.q);
                }
            }
        }
        previous = target;
        parentId = node;
        parent = point;
        lua_settop(lua, base);
    }
    if (publish && !emit) publishChainFallback(lua, chain, states, poses, 3);
    return 0;
}

void copyPosition(lua_State* lua, int from, int to, int first = 1) {
    for (int coordinate = 1; coordinate <= 3; ++coordinate) {
        lua_rawgeti(lua, from, coordinate);
        lua_rawseti(lua, to, first + coordinate - 1);
    }
}

int displaySaveMounts(lua_State* lua) {
    const int order = field(lua, 1, "order");
    const int chains = field(lua, 1, "chains");
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, order));
    for (lua_Integer i = 1; i <= count; ++i) {
        const int chain = index(lua, order, i);
        if (flag(lua, chain, "attach")) {
            const int source = poseRow(lua, 2, id(lua, chain, "attach"));
            const int state = index(lua, chains, i);
            const int target = field(lua, state, "attachSample");
            for (int j = 1; j <= 7; ++j) {
                lua_rawgeti(lua, source, j);
                lua_rawseti(lua, target, j);
            }
        }
        lua_settop(lua, chains);
    }
    return 0;
}

int displayReframe(lua_State* lua) {
    const int joints = field(lua, 1, "j");
    const int source = field(lua, 2, "attachSample");
    const auto destination = readPose(lua, 3, id(lua, 1, "attach"));
    const auto origin = position(lua, source);
    const Quat delta = destination.q * rotation(lua, source).inverse();
    const int scratch = field(lua, 2, "delta");
    setRotation(lua, scratch, delta);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, joints));
    for (lua_Integer i = flag(lua, 1, "root_swing") ? 1 : 2; i <= count; ++i) {
        const auto node = jointNode(lua, index(lua, joints, i));
        const int shown = poseRow(lua, 3, node);
        const Vec adjusted = destination.p + delta.rotate(position(lua, shown) - origin);
        setPosition(lua, shown, adjusted);
        if (indexFlag(lua, shown, 4)) setRotation(lua, shown, delta * rotation(lua, shown));
        lua_settop(lua, scratch);
    }
    return 0;
}

void setDisplayAnimation(lua_State* lua, int row, lua_Integer number, bool attached) {
    if (attached) lua_pushboolean(lua, false);
    else if (!lua_toboolean(lua, 5)) lua_pushvalue(lua, 5);
    else lua_rawgeti(lua, 5, number);
    lua_setfield(lua, row, "animation");
}

int displaySeed(lua_State* lua) {
    lua_settop(lua, 7);
    luaL_checkstack(lua, 24, "seeding the IAS display chain");
    const bool reset = lua_toboolean(lua, 6);
    const double bias = luaL_checknumber(lua, 7);
    const bool attached = flag(lua, 1, "attach");
    const int joints = field(lua, 1, "j");
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, joints));
    lua_Integer parent = 0;
    for (lua_Integer i = 1; i <= count; ++i) {
        const int row = index(lua, 2, i);
        const int joint = index(lua, joints, i);
        const auto node = jointNode(lua, joint);
        copyPosition(lua, row, field(lua, row, "before"));
        int shown = poseRow(lua, 4, node);
        if (!lua_toboolean(lua, shown)) {
            lua_pop(lua, 1);
            shown = poseRow(lua, 3, node);
        }
        constexpr Fields request{"requestX", "requestY", "requestZ"};
        lua_rawgeti(lua, shown, 1);
        lua_rawgeti(lua, shown, 2);
        lua_rawgeti(lua, shown, 3);
        const int shownX = lua_gettop(lua) - 2;
        const bool corrected = i > 1 && !reset && flag(lua, row, request.x);
        if (corrected || (i > 1 && bias > 0)) {
            Vec point{luaL_checknumber(lua, shownX), luaL_checknumber(lua, shownX + 1),
                      luaL_checknumber(lua, shownX + 2)};
            if (corrected) {
                const Vec offset = position(lua, row) - vector(lua, row, request);
                point = point + Vec{offset.x / 3, offset.y / 3, offset.z / 3};
            }
            if (i > 1 && bias > 0) {
                double weight = bias * static_cast<double>(i - 1);
                if (i == count) weight *= .5;
                const Vec goal = position(lua, poseRow(lua, 3, node));
                lua_pop(lua, 1);
                point = point + (goal - point) * weight;
            }
            setPosition(lua, row, point);
        } else {
            for (int coordinate = 1; coordinate <= 3; ++coordinate) {
                lua_pushvalue(lua, shownX + coordinate - 1);
                lua_rawseti(lua, row, coordinate);
            }
        }
        const char* keys[]{request.x, request.y, request.z};
        for (int coordinate = 3; coordinate >= 1; --coordinate)
            lua_setfield(lua, row, keys[coordinate - 1]);
        if (i > 1 && !reset) {
            setDisplayAnimation(lua, row, i, attached);
            if (!flag(lua, row, "animation")) {
                const int start = poseRow(lua, 3, parent);
                const int end = poseRow(lua, 3, node);
                updateAnimatedEdge(lua, row, joint, start, end);
            }
        }
        parent = node;
        lua_settop(lua, joints);
    }
    return 0;
}

int garmentJoint(lua_State* lua, lua_Integer node, bool parent) {
    lua_getfield(lua, 6, "joint");
    lua_pushinteger(lua, node);
    lua_pushboolean(lua, parent);
    lua_call(lua, 2, 1);
    return lua_gettop(lua);
}

int contactTarget(lua_State* lua, lua_Integer node, bool garment, bool parent) {
    if (garment) {
        const auto row = garmentJoint(lua, node, parent);
        if (lua_toboolean(lua, row)) return row;
        lua_pop(lua, 1);
    }
    return poseRow(lua, 3, node);
}

constexpr Fields velocityFields{"vx", "vy", "vz"};
constexpr Fields axisFields{"ax", "ay", "az"};

Vec predictContact(lua_State* lua, int row, int joint, Vec before, Vec target,
                   Vec parent, Vec bendOrigin, Vec force, bool bent, bool turned,
                   double ratio, bool fractional, Quat& basis, bool hasNext) {
    const double length = numericField(lua, row, "length");
    const Vec animated = vector(lua, row, animatedFields);
    Vec reference = animated;
    double spring = numericIndex(lua, joint, 2);
    double damping = numericIndex(lua, joint, 3);
    double retain = 1 - damping;
    if (fractional) {
        retain = std::pow(clamp(retain, 0, 1), ratio);
        damping = 1 - retain;
        retain *= ratio;
        const double base = clamp(1 - spring, 0, 1);
        const double exponent = ratio * ratio;
        spring = 1 - (exponent == 2 ? base * base : std::pow(base, exponent));
    }
    const auto predicted = before + vector(lua, row, velocityFields) * retain +
        (target - indexedVector(lua, row, 7)) * damping + force;
    Vec goal = target;
    if (bent) {
        if (turned) reference = basis.rotate(animated);
        goal = bendOrigin + reference * length;
    }
    Vec candidate = predicted + (goal - predicted) * spring - parent;
    const double squared = candidate.squared();
    if (squared >= edgeSquaredEpsilon) candidate = candidate * (1 / std::sqrt(squared));
    // The animated axis alone can prove separation from the authored cone.
    const auto freeDot = optionalNumber(lua, row, "freeDot", 2);
    const bool clear = squared >= edgeSquaredEpsilon && reference.dot(candidate) > freeDot;
    if (!clear) {
        const bool hasAxis = flag(lua, row, "ax");
        const double cosine = numericIndex(lua, joint, 4);
        if (squared < edgeSquaredEpsilon || hasAxis || cosine > -1) {
            if (indexFlag(lua, joint, 8)) {
                reference = vector(lua, row, referenceFields);
                if (turned) reference = basis.rotate(reference);
            }
            if (squared < edgeSquaredEpsilon) candidate = reference;
            if (hasAxis) {
                Vec axis = vector(lua, row, axisFields);
                if (turned) axis = basis.rotate(axis);
                setAxis(lua, row, axis);
                candidate = orientedLimit(lua, joint, reference, candidate, axis);
            } else {
                const double dot = reference.dot(candidate);
                if (dot < cosine && cosine > -1)
                    candidate = coneDirection(reference, candidate, dot, cosine, numericIndex(lua, joint, 5));
            }
        }
    }
    const Vec fitted = parent + candidate * length;
    Vec speed = fitted - before;
    if (fractional) speed = {speed.x / ratio, speed.y / ratio, speed.z / ratio};
    setVector(lua, row, velocityFields, speed);
    if (bent && hasNext) basis = swing(animated, length < edgeEpsilon ? animated : candidate);
    return fitted;
}

void publishContactParent(lua_State* lua, int parent, Vec fitted, Vec animated, int target) {
    auto actual = field(lua, parent, "provisional");
    if (!lua_toboolean(lua, actual)) {
        lua_pop(lua, 1);
        lua_createtable(lua, 7, 0);
        actual = lua_gettop(lua);
        lua_pushvalue(lua, actual);
        lua_setfield(lua, parent, "provisional");
    }
    const Vec point = position(lua, parent);
    const Quat turn = swing(animated, direction(fitted - point, animated));
    writePose(lua, actual, {point, turn * rotation(lua, target)});
    lua_getfield(lua, 6, "publish");
    lua_pushinteger(lua, id(lua, parent, "node"));
    lua_pushvalue(lua, actual);
    lua_call(lua, 2, 0);
    lua_pop(lua, 1);
}

int integrateContact(lua_State* lua) {
    lua_settop(lua, 6);
    luaL_checkstack(lua, 24, "IAS contact integration");
    const bool reset = lua_toboolean(lua, 5);
    const bool garment = lua_toboolean(lua, 6);
    const bool bent = flag(lua, 1, "bend");
    const bool rootSwing = flag(lua, 1, "root_swing");
    const int joints = field(lua, 1, "j");
    const int root = index(lua, 2, 1);
    const auto rootId = id(lua, root, "node");
    const int previousTarget = contactTarget(lua, rootId, garment, true);
    copyPosition(lua, root, field(lua, root, "before"));
    const Vec rootBefore = bent && !reset ? position(lua, root) : Vec{};
    Vec rootPoint = position(lua, previousTarget);
    setPosition(lua, root, rootPoint, 7);
    if (!reset && !rootSwing) {
        const int pinned = poseRow(lua, 4, rootId);
        if (lua_toboolean(lua, pinned) && indexFlag(lua, pinned, 1)) rootPoint = position(lua, pinned);
    }
    setPosition(lua, root, rootPoint);
    setVector(lua, root, historyFields, rootPoint);
    setVector(lua, root, velocityFields, {});
    lua_settop(lua, previousTarget);
    Vec previousOld = rootBefore;
    Vec fitted = rootPoint;
    const bool fractional = flag(lua, 2, "timeRatio");
    const auto ratio = fractional ? numericField(lua, 2, "timeRatio") : 1;
    Vec force = position(lua, field(lua, 1, "force"));
    if (fractional) force = force * (ratio * ratio);
    lua_pop(lua, 1);
    Quat basis;
    const auto last = static_cast<lua_Integer>(lua_rawlen(lua, joints));
    for (lua_Integer n = 2; n <= last; ++n) {
        const int row = index(lua, 2, n);
        const int joint = index(lua, joints, n);
        const auto node = id(lua, row, "node");
        if (garment && n > 2) {
            const auto parentId = id(lua, index(lua, 2, n - 1), "node");
            lua_pop(lua, 1);
            garmentJoint(lua, parentId, true);
            lua_replace(lua, previousTarget);
        }
        const int target = contactTarget(lua, node, garment, false);
        updateAnimatedEdge(lua, row, joint, previousTarget, target);
        const Vec targetPoint = position(lua, target);
        copyPosition(lua, row, field(lua, row, "before"));
        lua_pop(lua, 1);
        if (reset) {
            fitted = targetPoint;
            setVector(lua, row, velocityFields, {});
        } else {
            const Vec before = position(lua, row);
            fitted = predictContact(lua, row, joint, before, targetPoint, fitted,
                previousOld + rootPoint - rootBefore, force, bent, bent && n > 2,
                ratio, fractional, basis, n < last);
            previousOld = before;
        }
        setPosition(lua, row, fitted);
        setVector(lua, row, historyFields, fitted);
        setPosition(lua, row, targetPoint, 7);
        if (garment && (n > 2 || rootSwing)) {
            const int parent = index(lua, 2, n - 1);
            publishContactParent(lua, parent, fitted, vector(lua, row, animatedFields), previousTarget);
            lua_pop(lua, 1);
        }
        lua_pushvalue(lua, target);
        lua_replace(lua, previousTarget);
        lua_settop(lua, previousTarget);
    }
    if (garment) garmentJoint(lua, id(lua, index(lua, 2, last), "node"), true);
    return 0;
}

int ordinaryBranch(lua_State* lua, int joints) {
    const auto attach = id(lua, 1, "attach");
    const auto source = readPose(lua, 4, attach);
    const auto destination = readPose(lua, 5, attach);
    const auto change = destination.q * source.q.inverse();
    lua_newtable(lua);
    const int branch = lua_gettop(lua);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, joints));
    for (lua_Integer n = 1; n <= count; ++n) {
        const int ids = index(lua, index(lua, joints, n), 1);
        const auto size = static_cast<lua_Integer>(lua_rawlen(lua, ids));
        for (lua_Integer i = 1; i <= size; ++i) {
            const auto node = luaL_checkinteger(lua, index(lua, ids, i));
            lua_pop(lua, 1);
            const auto pose = readPose(lua, 4, node);
            lua_createtable(lua, 7, 0);
            writePose(lua, lua_gettop(lua), {destination.p + change.rotate(pose.p - source.p), change * pose.q});
            lua_rawseti(lua, branch, node);
        }
        lua_settop(lua, branch);
    }
    return branch;
}

Vec projectOrdinaryContacts(lua_State* lua, int contacts, Vec point, Vec fallback, double width) {
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, contacts));
    for (lua_Integer i = 1; i <= count; ++i) {
        const auto id = luaL_checkinteger(lua, index(lua, contacts, i));
        lua_pop(lua, 1);
        const int collider = index(lua, 3, id);
        auto delta = point - position(lua, collider);
        const auto axis = indexedVector(lua, collider, 4);
        const double radius = numericIndex(lua, collider, 8);
        if (numericIndex(lua, collider, 9) == 2) {
            const auto push = width + radius - delta.dot(axis);
            if (push > 0) point = point + axis * push;
        } else {
            const double t = std::max(0., std::min(1., delta.dot(axis) * numericIndex(lua, collider, 7)));
            delta = delta - axis * t;
            const double squared = delta.squared();
            const bool inside = flag(lua, collider, "inside");
            const double reach = inside ? std::max(0., radius - width) : width + radius;
            if (inside ? squared > reach * reach : squared < reach * reach)
                point = point - delta + direction(delta, fallback) * reach;
        }
        lua_pop(lua, 1);
    }
    return point;
}

int integrateOrdinary(lua_State* lua) {
    lua_settop(lua, 8);
    luaL_checkstack(lua, 24, "IAS ordinary integration");
    const bool reset = lua_toboolean(lua, 6);
    const bool project = lua_toboolean(lua, 7);
    const bool defer = lua_toboolean(lua, 8);
    const bool rootSwing = flag(lua, 1, "root_swing");
    const bool bent = flag(lua, 1, "bend");
    const int joints = field(lua, 1, "j");
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, joints));
    const int poses = flag(lua, 1, "attach") ? ordinaryBranch(lua, joints) : 4;
    if (!project) {
        for (lua_Integer n = 1; n <= count; ++n) {
            const auto row = index(lua, 2, n);
            copyPosition(lua, row, row, 11);
            lua_pop(lua, 1);
        }
    }
    const int basisRow = field(lua, 2, "basis");
    Quat basis;
    setRotation(lua, basisRow, basis);
    const Vec force = !project && !reset ? position(lua, field(lua, 1, "force")) : Vec{};
    const int saved = lua_gettop(lua);
    Pose previous;
    Vec parent;
    Vec rootBefore, rootPoint, previousOld;
    for (lua_Integer n = 1; n <= count; ++n) {
        const int row = index(lua, 2, n);
        const int joint = index(lua, joints, n);
        const auto node = jointNode(lua, joint);
        const Pose target = readPose(lua, poses, node);
        if (n == 1 || reset) {
            parent = target.p;
            if (n == 1 && !reset) {
                if (!rootSwing) {
                    const int pinned = poseRow(lua, 5, node);
                    if (lua_toboolean(lua, pinned) && indexFlag(lua, pinned, 1)) parent = position(lua, pinned);
                    lua_pop(lua, 1);
                }
                if (bent && !project) rootBefore = previousOld = indexedVector(lua, row, 11);
                rootPoint = parent;
            }
            setPosition(lua, row, parent);
            setPosition(lua, row, parent, 4);
        } else {
            const Vec offset = target.p - previous.p;
            const double length = std::sqrt(offset.squared());
            const auto animated = direction(offset, {0, 0, 1});
            Vec reference = basis.rotate(animated);
            const Vec current = position(lua, row);
            Vec point = current;
            if (!project) {
                const auto weights = motionWeights(lua, joint, 1, 1, false);
                // The ordinary integrator adds the authored force directly.
                point = current + (current - indexedVector(lua, row, 4)) * weights.retain +
                    (target.p - indexedVector(lua, row, 7)) * weights.damping + force;
                const Vec goal = bent ? previousOld + rootPoint - rootBefore + reference * length : target.p;
                point = point + (goal - point) * weights.spring;
                previousOld = current;
            }
            if (indexFlag(lua, joint, 8))
                reference = direction(basis.rotate(previous.q.rotate(indexedVector(lua, joint, 8))), animated);
            const bool hasAxis = indexFlag(lua, joint, 11);
            const Vec axis = hasAxis ? basis.rotate(previous.q.rotate(indexedVector(lua, joint, 14))) : Vec{};
            const auto constrain = [&](Vec input) {
                if (!hasAxis) return fitOrdinaryCone(lua, joint, input, parent, reference, length);
                const auto fitted = orientedLimit(lua, joint, reference, direction(input - parent, reference), axis);
                return parent + fitted * length;
            };
            point = constrain(point);
            const int contacts = index(lua, joint, 7);
            if (lua_rawlen(lua, contacts) > 0) {
                const auto width = numericIndex(lua, joint, 6);
                for (int iteration = 0; iteration < 8; ++iteration) {
                    const auto pushed = projectOrdinaryContacts(lua, contacts, point, reference, width);
                    const auto delta = pushed - point;
                    if (std::abs(delta.x) + std::abs(delta.y) + std::abs(delta.z) < 1.e-6) break;
                    const auto fitted = constrain(pushed);
                    if (fitted == point) break;
                    point = fitted;
                }
            }
            if (!project) setPosition(lua, row, current, 4);
            setPosition(lua, row, point);
            if (bent && n < count) {
                basis = swing(animated, direction(point - parent, animated));
                setRotation(lua, basisRow, basis);
            }
            parent = point;
        }
        setPosition(lua, row, target.p, 7);
        previous = target;
        lua_settop(lua, saved);
    }
    if (!defer) publishChainFallback(lua, 1, 2, poses, 5);
    return 0;
}

int bindWorldFitters(lua_State* lua) {
    luaL_checktype(lua, 1, LUA_TFUNCTION);
    for (auto fn : {predictLeaf, fitSwing, fitWorld}) {
        lua_pushvalue(lua, 1);
        lua_pushcclosure(lua, fn, 1);
    }
    return 3;
}

} // namespace

Vec fitOrientedPosition(lua_State* lua, int joint, int axis, Vec point, Vec parent, Vec reference, double length) {
    const Vec candidate = direction(point - parent, reference);
    const Vec fitted = flag(lua, axis, "hinge") ?
        fitHinge({vector(lua, axis, {"x", "y", "z"}), vector(lua, axis, {"a", "b", "c"}),
                  vector(lua, axis, {"u", "v", "w"})}, candidate, numericIndex(lua, joint, 12)) :
        orientedLimit(lua, joint, reference, candidate, position(lua, axis));
    return parent + fitted * length;
}

void installChainKernels(lua_State* lua) {
    static const luaL_Reg kernels[] = {
        {"fitChain", fitChain}, {"fitContactCone", fitContactCone}, {"bindFitStrip", bindFitStrip},
        {"bindWorldFitters", bindWorldFitters}, {"integrateContact", integrateContact},
        {"integrateOrdinary", integrateOrdinary}, {"displaySaveMounts", displaySaveMounts},
        {"displayReframe", displayReframe}, {"displaySeed", displaySeed}, {nullptr, nullptr}
    };
    luaL_newlib(lua, kernels);
    lua_setglobal(lua, "IASPalChainKernels");
}

} // namespace ias::game
