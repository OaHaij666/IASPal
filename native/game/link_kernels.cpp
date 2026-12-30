#include "link_kernels.hpp"

#include "../solver.h"

#include <algorithm>
#include <cmath>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {
int getIndex(lua_State *lua, int table, lua_Integer field) {
    lua_rawgeti(lua, table, field);
    return lua_gettop(lua);
}

int getField(lua_State *lua, int table, const char *name) {
    lua_getfield(lua, table, name);
    return lua_gettop(lua);
}

double checkedNumber(lua_State *lua, int index) {
    int number = 0;
    const auto value = lua_tonumberx(lua, index, &number);
    return number ? value : luaL_checknumber(lua, index);
}

double indexNumber(lua_State *lua, int table, int field) {
    lua_rawgeti(lua, table, field);
    const auto value = checkedNumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

double fieldNumber(lua_State *lua, int table, const char *name) {
    lua_getfield(lua, table, name);
    const auto value = checkedNumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

bool indexFlag(lua_State *lua, int table, int field) {
    lua_rawgeti(lua, table, field);
    const auto enabled = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return enabled;
}

bool fieldFlag(lua_State *lua, int table, const char *name) {
    lua_getfield(lua, table, name);
    const auto enabled = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return enabled;
}

Vec position(lua_State *lua, int row) {
    lua_rawgeti(lua, row, 1);
    lua_rawgeti(lua, row, 2);
    lua_rawgeti(lua, row, 3);
    const Vec value{checkedNumber(lua, -3), checkedNumber(lua, -2), checkedNumber(lua, -1)};
    lua_pop(lua, 3);
    return value;
}

void putPosition(lua_State *lua, int row, Vec value) {
    lua_pushnumber(lua, value.x);
    lua_rawseti(lua, row, 1);
    lua_pushnumber(lua, value.y);
    lua_rawseti(lua, row, 2);
    lua_pushnumber(lua, value.z);
    lua_rawseti(lua, row, 3);
}

void revise(lua_State *lua, int row) {
    lua_getfield(lua, row, "revision");
    if (!lua_toboolean(lua, -1)) {
        lua_pop(lua, 1);
        return;
    }
    lua_pushinteger(lua, 1);
    lua_arith(lua, LUA_OPADD);
    lua_setfield(lua, row, "revision");
}

Vec samplePosition(lua_State *lua, int row) {
    const auto a = getField(lua, row, "a");
    const auto b = getField(lua, row, "b");
    const auto first = position(lua, a);
    const auto next = position(lua, b);
    const auto sampled = first + (next - first) * fieldNumber(lua, row, "t");
    lua_pop(lua, 2);
    putPosition(lua, row, sampled);
    return sampled;
}

void moveSample(lua_State *lua, int row, Vec delta) {
    const auto a = getField(lua, row, "a");
    const auto b = getField(lua, row, "b");
    const auto u = fieldNumber(lua, row, "u");
    const auto t = fieldNumber(lua, row, "t");
    putPosition(lua, a, position(lua, a) + delta * u);
    putPosition(lua, b, position(lua, b) + delta * t);
    if (u != 0)
        revise(lua, a);
    revise(lua, b);
    lua_pop(lua, 2);
}

Vec averageDisplacement(lua_State *lua, int states, int joints, int poses) {
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, states));
    Vec displacement{};
    for (lua_Integer i = 2; i <= count; ++i) {
        const auto particle = getIndex(lua, states, i);
        lua_rawgeti(lua, joints, i);
        lua_rawgeti(lua, -1, 1);
        lua_rawgeti(lua, -1, 1);
        const auto id = luaL_checkinteger(lua, -1);
        // Guided targets can inherit poses through __index.
        lua_geti(lua, poses, id);
        const auto animated = lua_gettop(lua);
        displacement = displacement + (position(lua, particle) - position(lua, animated));
        lua_pop(lua, 5);
    }
    return displacement * (1. / static_cast<double>(count - 1));
}

void translateChain(lua_State *lua, int states, Vec translation, double weight) {
    translation = translation * weight;
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, states));
    for (lua_Integer i = 2; i <= count; ++i) {
        const auto row = getIndex(lua, states, i);
        putPosition(lua, row, position(lua, row) + translation);
        revise(lua, row);
        lua_pop(lua, 1);
    }
}

double projectTranslation(lua_State *lua, double strength, double limit) {
    const auto a = getField(lua, 1, "a");
    const auto b = getField(lua, 1, "b");
    const auto jb = getField(lua, 1, "jb");
    const auto offsetB = averageDisplacement(lua, b, jb, 2);
    const auto ja = getField(lua, 1, "ja");
    const auto offsetA = averageDisplacement(lua, a, ja, 2);
    const auto delta = offsetB - offsetA;
    const auto length = std::sqrt(delta.squared());
    if (length < 1.e-8)
        return 0;
    const auto translation = delta * std::min(strength, limit / length);
    translateChain(lua, a, translation, fieldNumber(lua, 1, "weightA"));
    translateChain(lua, b, translation, fieldNumber(lua, 1, "weightB"));
    return std::sqrt(translation.squared());
}

double projectEdge(lua_State *lua, int edge, double strength, double limit, bool segmentVisits) {
    const auto left = getIndex(lua, edge, 1);
    const auto right = getIndex(lua, edge, 2);
    const auto inverseMass = getField(lua, edge, "inverseMass");
    const bool weighted = lua_toboolean(lua, inverseMass);
    // The link binder assigns an inverse mass to every edge with a virtual row.
    const auto leftVirtual = weighted && fieldFlag(lua, left, "mass");
    const auto rightVirtual = weighted && fieldFlag(lua, right, "mass");
    // Recompute virtual rows before visiting each edge. Earlier edges may
    // already have corrected the shared particle endpoints.
    const auto leftPosition = leftVirtual ? samplePosition(lua, left) : position(lua, left);
    const auto rightPosition = rightVirtual ? samplePosition(lua, right) : position(lua, right);
    auto delta = rightPosition - leftPosition;
    const auto distance = std::sqrt(delta.squared());
    const auto low = indexNumber(lua, edge, 9);
    const auto high = indexNumber(lua, edge, 10);
    if (!(distance < low || distance > high || limit < 0)) {
        if (segmentVisits) {
            if (indexFlag(lua, edge, 7))
                revise(lua, left);
            if (indexFlag(lua, edge, 8))
                revise(lua, right);
        }
        return 0;
    }

    auto correction = (distance - (distance < low ? low : high)) * strength;
    if (correction > limit)
        correction = limit;
    if (correction < -limit)
        correction = -limit;
    double inverseDistance = 1;
    if (distance > 1.e-7) {
        inverseDistance = 1 / distance;
    } else {
        const auto restLength = fieldNumber(lua, edge, "length");
        if (restLength > 1.e-7) {
            delta = {fieldNumber(lua, edge, "rx"), fieldNumber(lua, edge, "ry"), fieldNumber(lua, edge, "rz")};
            inverseDistance = 1 / restLength;
        } else {
            delta = {1, 0, 0};
        }
    }
    const auto moveLeft = indexFlag(lua, edge, 7);
    const auto moveRight = indexFlag(lua, edge, 8);
    const auto amount = weighted ? correction * checkedNumber(lua, inverseMass) :
                                  (moveLeft && moveRight ? correction / 2 : correction);
    delta = (delta * inverseDistance) * amount;
    if (leftVirtual) {
        moveSample(lua, left, delta);
    } else if (moveLeft) {
        putPosition(lua, left, leftPosition + delta);
        revise(lua, left);
    }
    if (rightVirtual) {
        moveSample(lua, right, {-delta.x, -delta.y, -delta.z});
    } else if (moveRight) {
        const auto base = leftVirtual || (moveLeft && lua_rawequal(lua, left, right)) ?
                          position(lua, right) : rightPosition;
        putPosition(lua, right, base - delta);
        revise(lua, right);
    }
    return correction < 0 ? -correction : correction;
}

int linkProjection(lua_State *lua) {
    luaL_checktype(lua, 1, LUA_TTABLE);
    // Reserve room for the rows, joint descriptors and stack temporaries.
    luaL_checkstack(lua, 16, "IAS link projection");
    const bool hasGain = lua_toboolean(lua, 3);
    const auto strength = hasGain ? checkedNumber(lua, 3) : fieldNumber(lua, 1, "strength");
    const auto limit = fieldNumber(lua, 1, "limit");
    const auto edges = getField(lua, 1, "edges");
    double residual = 0;
    if (!lua_toboolean(lua, edges)) {
        residual = projectTranslation(lua, strength, limit);
    } else {
        const auto count = static_cast<lua_Integer>(lua_rawlen(lua, edges));
        const auto segmentVisits = fieldFlag(lua, 1, "segmentVisits");
        for (lua_Integer i = 1; i <= count; ++i) {
            const auto edge = getIndex(lua, edges, i);
            residual = std::max(residual, projectEdge(lua, edge, strength, limit, segmentVisits));
            lua_settop(lua, edges);
        }
    }
    lua_pushnumber(lua, residual);
    return 1;
}
}

void installLinkKernels(lua_State *lua) {
    lua_pushcfunction(lua, linkProjection);
    lua_setglobal(lua, "IASPalLinkProjection");
}
}
