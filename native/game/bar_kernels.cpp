#include "bar_kernels.hpp"

#include "../solver.h"
#include <algorithm>
#include <cmath>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

double indexedNumber(lua_State* lua, int table, int index) {
    lua_rawgeti(lua, table, index);
    const double value = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

Vec readVec(lua_State* lua, int table, int first = 1) {
    return {indexedNumber(lua, table, first), indexedNumber(lua, table, first + 1),
            indexedNumber(lua, table, first + 2)};
}

void writeVec(lua_State* lua, int table, Vec value) {
    lua_pushnumber(lua, value.x);
    lua_rawseti(lua, table, 1);
    lua_pushnumber(lua, value.y);
    lua_rawseti(lua, table, 2);
    lua_pushnumber(lua, value.z);
    lua_rawseti(lua, table, 3);
}

double fieldNumber(lua_State* lua, int table, const char* field) {
    lua_getfield(lua, table, field);
    const double value = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

void setNumber(lua_State* lua, int table, const char* field, double value) {
    lua_pushnumber(lua, value);
    lua_setfield(lua, table, field);
}

void markDirty(lua_State* lua, int table) {
    lua_pushboolean(lua, 1);
    lua_setfield(lua, table, "dirty");
}

Vec unit(Vec value, Vec fallback) {
    const double length = std::sqrt(value.squared());
    return length > 1e-7 ? value * (1 / length) : fallback;
}

Vec barNormal(Vec axis) {
    const Vec reference = unit(axis, {0, 1, 0});
    const Vec across = std::abs(reference.x) < .8 ? Vec{1, 0, 0} : Vec{0, 1, 0};
    return unit(reference.cross(across), {0, 0, 1});
}

double correctDepth(lua_State* lua, int hit, Vec normal, double depth, bool second, bool twisted) {
    bool hasPrevious = false;
    if (second) {
        lua_getfield(lua, hit, "depth");
        hasPrevious = lua_toboolean(lua, -1);
        if (hasPrevious) {
            const double previous = luaL_checknumber(lua, -1);
            const Vec last = {fieldNumber(lua, hit, "x"), fieldNumber(lua, hit, "y"),
                              fieldNumber(lua, hit, "z")};
            const double ratio = depth * normal.dot(last) / previous;
            // Only extrapolate a shrinking error and keep the maximum correction bounded.
            if (ratio > 0 && ratio < 1)
                depth = depth * (twisted ? .75 : 1.) / (1 - std::min(ratio, .75));
        }
        lua_pop(lua, 1);
    }
    if (!hasPrevious) {
        setNumber(lua, hit, "depth", depth);
        setNumber(lua, hit, "x", normal.x);
        setNumber(lua, hit, "y", normal.y);
        setNumber(lua, hit, "z", normal.z);
    }
    if (!twisted) return depth;
    return second ? depth + std::min(.0005, .05 * depth) : depth * .75;
}

int projectBar(lua_State* lua) {
    luaL_checktype(lua, 1, LUA_TTABLE);
    luaL_checktype(lua, 2, LUA_TTABLE);
    const bool second = lua_toboolean(lua, 3);
    const bool twisted = lua_toboolean(lua, 4);
    const Vec translation = readVec(lua, 2);
    const Vec orientation = readVec(lua, 2, 4);
    const Quat rotation{orientation.x, orientation.y, orientation.z, indexedNumber(lua, 2, 7)};
    lua_getfield(lua, 1, "shape");
    const int shape = lua_gettop(lua);
    const Vec origin = rotation.rotate(readVec(lua, shape, 3)) + translation;
    Vec axis;
    if (indexedNumber(lua, shape, 10) == 1)
        axis = rotation.rotate(readVec(lua, shape, 6)) + translation - origin;
    const double axisSquared = axis.squared();
    lua_pop(lua, 1);
    lua_getfield(lua, 1, "state");
    const int owner = lua_gettop(lua);

    double residual = 0;
    Vec ownerPosition;
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, 1));
    for (lua_Integer i = 1; i <= count; ++i) {
        lua_settop(lua, owner);
        lua_rawgeti(lua, 1, i);
        const int hit = lua_gettop(lua);
        if (!second) {
            lua_pushnil(lua);
            lua_setfield(lua, hit, "depth");
        }
        lua_getfield(lua, hit, "state");
        const int state = lua_gettop(lua);
        if (lua_rawequal(lua, state, owner)) continue;

        // Earlier hits may have changed this particle through a shared state row.
        const Vec position = readVec(lua, state);
        Vec offset = position - origin;
        const double t = axisSquared > 1e-14 ?
            std::max(0., std::min(offset.dot(axis) / axisSquared, 1.)) : 0.;
        offset = offset - axis * t;
        const double squared = offset.squared();
        const double radius = fieldNumber(lua, hit, "radius");
        if (!(squared < radius * radius)) continue;
        const double distance = std::sqrt(squared);
        const double depth = radius - distance;
        if (!(depth >= 1e-6)) continue;

        const Vec normal = distance > 1e-7 ? offset * (1 / distance) : barNormal(axis);
        const double corrected = correctDepth(lua, hit, normal, depth, second, twisted);
        const Vec shift = normal * (corrected * .5);
        writeVec(lua, state, position + shift);
        // Self hits are excluded, so the owner can be written after all receivers.
        if (residual == 0) ownerPosition = readVec(lua, owner);
        ownerPosition = ownerPosition - shift;
        lua_getfield(lua, hit, "chain");
        markDirty(lua, lua_gettop(lua));
        residual = std::max(residual, corrected);
    }
    if (residual > 0) {
        writeVec(lua, owner, ownerPosition);
        lua_getfield(lua, 1, "owner");
        markDirty(lua, lua_gettop(lua));
    }
    if (residual == 0) lua_pushinteger(lua, 0);
    else lua_pushnumber(lua, residual);
    return 1;
}

} // namespace

void installBarKernels(lua_State* lua) {
    lua_pushcfunction(lua, projectBar);
    lua_setglobal(lua, "IASPalProjectBar");
}

} // namespace ias::game
