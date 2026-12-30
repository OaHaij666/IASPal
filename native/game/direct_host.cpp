#include "direct_host.hpp"

#include "../solver.h"

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

enum Operation {
    Borrow = 1,
    Colliders,
    Integrate,
    ResolveStripPoints,
    WriteOverrides,
    PrepareLinks,
    SolveIslands,
    SolveStrips,
    SaveComponent,
    TailWeight,
    EdgeFrame,
    FitChain,
    RecoverTails,
    RememberDynamic
};

int field(lua_State* lua, int table, const char* key) {
    lua_getfield(lua, table, key);
    return lua_gettop(lua);
}

int item(lua_State* lua, int table, lua_Integer i) {
    lua_rawgeti(lua, table, i);
    return lua_gettop(lua);
}

bool flag(lua_State* lua, int table, const char* key) {
    const bool active = lua_toboolean(lua, field(lua, table, key));
    lua_pop(lua, 1);
    return active;
}

void put(lua_State* lua, int table, const char* key, int value) {
    lua_pushvalue(lua, value);
    lua_setfield(lua, table, key);
}

void clear(lua_State* lua, int table, const char* key) {
    lua_pushnil(lua);
    lua_setfield(lua, table, key);
}

int value(lua_State* lua, int i) {
    lua_pushvalue(lua, i);
    return lua_gettop(lua);
}

template<class... Indexes>
void call(lua_State* lua, Operation operation, Indexes... indices) {
    value(lua, lua_upvalueindex(operation));
    (value(lua, indices), ...);
    lua_call(lua, sizeof...(indices), 0);
}

int profile(lua_State* lua, int object) {
    const int profiles = field(lua, object, "profiles");
    item(lua, profiles, 1);
    lua_remove(lua, profiles);
    return profiles;
}

int sampleTargets(lua_State* lua, int p) {
    const int garment = field(lua, 1, "garment");
    field(lua, garment, "targets");
    value(lua, 2);
    value(lua, p);
    lua_call(lua, 2, 1);
    lua_remove(lua, garment);
    return garment;
}

int borrowedTargets(lua_State* lua, int fixed, int p) {
    if (!lua_toboolean(lua, fixed)) return sampleTargets(lua, p);
    const int targets = field(lua, fixed, "targets");
    if (lua_toboolean(lua, targets)) return targets;
    lua_pop(lua, 1);
    return sampleTargets(lua, p);
}

bool tryBorrow(lua_State* lua, int p, int targets, int over, int reset) {
    if (!flag(lua, p, "bucket") && !flag(lua, p, "borrowable")) return false;
    call(lua, Borrow, p, targets, over, reset);
    const int group = field(lua, p, "directGroup");
    const bool borrowed = flag(lua, group, "borrowed");
    lua_pop(lua, 1);
    return borrowed;
}

void save(lua_State* lua, int p, bool fixed) {
    const int group = field(lua, p, "directGroup");
    if (lua_toboolean(lua, group) && flag(lua, group, "record")) {
        if (fixed) {
            const int tick = field(lua, p, "saveTick");
            call(lua, SaveComponent, group, tick);
            lua_pop(lua, 1);
        } else {
            call(lua, SaveComponent, group);
        }
    }
    lua_pop(lua, 1);
}

int directStep(lua_State* lua) {
    lua_settop(lua, 4);
    luaL_checkstack(lua, 32, "IAS direct simulation");
    const bool reset = lua_toboolean(lua, 3);
    const int p = profile(lua, 1);
    const int targets = sampleTargets(lua, p);
    put(lua, p, "targets", targets);
    const int over = field(lua, 1, "overrides");
    if (tryBorrow(lua, p, targets, over, 3)) {
        if (reset) value(lua, over);
        else field(lua, 1, "direct");
        return 1;
    }

    call(lua, Colliders, p, 2);
    const int order = field(lua, p, "order");
    const int chains = field(lua, p, "chains");
    const auto count = lua_rawlen(lua, chains);
    for (std::size_t n = 1; n <= count; ++n) {
        const int ch = item(lua, order, n);
        const int states = item(lua, chains, n);
        put(lua, states, "garmentFrames", targets);
        call(lua, Integrate, ch, states, targets, over, 3);
        call(lua, ResolveStripPoints, ch, states, p, 3);
        if (reset) call(lua, WriteOverrides, ch, states, targets, over);
        lua_pop(lua, 2);
    }
    call(lua, PrepareLinks, 1, p, targets);
    if (reset) {
        if (flag(lua, p, "dynamicOnly")) {
            value(lua, 4);
            value(lua, p);
            value(lua, targets);
            value(lua, over);
            lua_pushboolean(lua, true);
            lua_call(lua, 4, 0);
        } else {
            call(lua, SolveIslands, p, targets, over, 3);
        }
        for (std::size_t n = 1; n <= count; ++n) {
            clear(lua, item(lua, chains, n), "dynamicDirty");
            lua_pop(lua, 1);
        }
    } else {
        lua_pushboolean(lua, !flag(lua, 1, "live"));
        call(lua, SolveStrips, p, targets, over, lua_gettop(lua));
        lua_pop(lua, 1);
    }
    save(lua, p, true);
    if (reset || flag(lua, 1, "live")) value(lua, over);
    else field(lua, 1, "direct");
    return 1;
}

Vec point(lua_State* lua, int row) {
    const double x = luaL_checknumber(lua, item(lua, row, 1));
    const double y = luaL_checknumber(lua, item(lua, row, 2));
    const double z = luaL_checknumber(lua, item(lua, row, 3));
    lua_pop(lua, 3);
    return {x, y, z};
}

void setPoint(lua_State* lua, int row, Vec p) {
    lua_pushnumber(lua, p.x);
    lua_rawseti(lua, row, 1);
    lua_pushnumber(lua, p.y);
    lua_rawseti(lua, row, 2);
    lua_pushnumber(lua, p.z);
    lua_rawseti(lua, row, 3);
}

void remember(lua_State* lua, int k) {
    const int history = field(lua, k, "before");
    // At spawn, the history can contain nil before the first seeded position.
    for (int i = 1; i <= 3; ++i) {
        item(lua, k, i);
        lua_rawseti(lua, history, i);
    }
    lua_pop(lua, 1);
}

Vec readRequest(lua_State* lua, int k) {
    const double x = luaL_checknumber(lua, field(lua, k, "requestX"));
    const double y = luaL_checknumber(lua, field(lua, k, "requestY"));
    const double z = luaL_checknumber(lua, field(lua, k, "requestZ"));
    lua_pop(lua, 3);
    return {x, y, z};
}

void writeRequest(lua_State* lua, int k, Vec p) {
    lua_pushnumber(lua, p.x);
    lua_setfield(lua, k, "requestX");
    lua_pushnumber(lua, p.y);
    lua_setfield(lua, k, "requestY");
    lua_pushnumber(lua, p.z);
    lua_setfield(lua, k, "requestZ");
}

void assignAnimation(lua_State* lua, int k, int base, int joints, int targets,
                     std::size_t index, std::size_t count, lua_Integer node, lua_Integer parent) {
    const int top = lua_gettop(lua);
    if (index >= count) lua_pushboolean(lua, false);
    else if (!lua_toboolean(lua, base)) value(lua, base);
    else item(lua, base, index);
    const bool borrowed = lua_toboolean(lua, -1);
    lua_setfield(lua, k, "animation");
    if (!borrowed) {
        const int joint = item(lua, joints, index);
        const int parentSample = item(lua, targets, parent);
        const int target = item(lua, targets, node);
        call(lua, EdgeFrame, k, joint, parentSample, target);
    }
    lua_settop(lua, top);
}

void seedDisplay(lua_State* lua, int p, int ch, int states, int targets, int base, bool tails) {
    const bool reset = lua_toboolean(lua, 4);
    put(lua, states, "garmentFrames", targets);
    if (reset) clear(lua, states, "pointList");
    double bias = 0.;
    if (tails) {
        value(lua, lua_upvalueindex(TailWeight));
        for (const int argument : {p, states, ch, targets, 6, 4}) value(lua, argument);
        lua_call(lua, 6, 1);
        bias = luaL_checknumber(lua, -1);
        lua_pop(lua, 1);
    }
    const int joints = field(lua, ch, "j");
    const auto count = lua_rawlen(lua, states);
    lua_Integer parent = 0;
    for (std::size_t j = 1; j <= count; ++j) {
        const int k = item(lua, states, j);
        remember(lua, k);
        const auto node = lua_tointeger(lua, field(lua, k, "node"));
        const int shown = item(lua, 3, node);
        if (!lua_toboolean(lua, shown)) {
            lua_pop(lua, 1);
            item(lua, 2, node);
        }
        const Vec request = point(lua, shown);
        if (j > 1 && !reset) {
            const auto prior = point(lua, k) - readRequest(lua, k);
            Vec current = request + Vec{prior.x / 3, prior.y / 3, prior.z / 3};
            if (bias > 0) {
                const int target = item(lua, targets, node);
                double weight = bias * (j - 1);
                if (j == count) weight *= .5;
                current = current + (point(lua, target) - current) * weight;
                lua_pop(lua, 1);
            }
            setPoint(lua, k, current);
            assignAnimation(lua, k, base, joints, targets, j, count, node, parent);
        } else {
            setPoint(lua, k, request);
        }
        writeRequest(lua, k, request);
        parent = node;
        lua_settop(lua, joints);
    }
    lua_pop(lua, 1);
    if (!reset) {
        lua_pushinteger(lua, 2);
        call(lua, FitChain, ch, states, lua_gettop(lua));
        lua_pop(lua, 1);
        call(lua, ResolveStripPoints, ch, states, p, 4);
    }
}

int directDisplay(lua_State* lua) {
    lua_settop(lua, 6);
    luaL_checkstack(lua, 48, "IAS direct display");
    const bool reset = lua_toboolean(lua, 4);
    const bool sameSample = lua_toboolean(lua, 5);
    const double dt = lua_toboolean(lua, 6) ? luaL_checknumber(lua, 6) : 1. / 60.;
    const int p = profile(lua, 1);
    const int fixed = sameSample ? profile(lua, 5) : value(lua, 5);
    const bool tails = flag(lua, p, "tails");
    if (reset) {
        clear(lua, p, "tailClock");
    } else if (tails) {
        const double clock = lua_tonumber(lua, field(lua, p, "tailClock"));
        lua_pop(lua, 1);
        lua_pushnumber(lua, clock + dt);
        lua_setfield(lua, p, "tailClock");
    }
    const int targets = borrowedTargets(lua, fixed, p);
    if (tryBorrow(lua, p, targets, 3, 4)) {
        value(lua, 3);
        return 1;
    }
    if (sameSample) {
        const int directGroup = field(lua, fixed, "directGroup");
        const bool borrowed = lua_toboolean(lua, directGroup) && flag(lua, directGroup, "borrowed");
        lua_pop(lua, 1);
        if (borrowed) {
            lua_pushnil(lua);
            lua_replace(lua, fixed);
        }
    }
    call(lua, Colliders, p, 2, fixed);
    const int order = field(lua, p, "order");
    const int chains = field(lua, p, "chains");
    const int fixedChains = lua_toboolean(lua, fixed) ? field(lua, fixed, "chains") : value(lua, fixed);
    const auto count = lua_rawlen(lua, chains);
    for (std::size_t n = 1; n <= count; ++n) {
        const int ch = item(lua, order, n);
        const int states = item(lua, chains, n);
        const int base = lua_toboolean(lua, fixedChains) ? item(lua, fixedChains, n) : value(lua, fixedChains);
        seedDisplay(lua, p, ch, states, targets, base, tails);
        lua_settop(lua, fixedChains);
    }
    if (!reset) {
        call(lua, PrepareLinks, 1, p, targets, fixed);
        lua_pushboolean(lua, false);
        call(lua, SolveStrips, p, targets, 3, lua_gettop(lua));
        lua_pop(lua, 1);
        if (tails) {
            lua_pushnumber(lua, dt);
            call(lua, RecoverTails, p, targets, 3, lua_gettop(lua));
            lua_pop(lua, 1);
        }
    } else {
        call(lua, RememberDynamic, p, 3);
    }
    save(lua, p, false);
    value(lua, 3);
    return 1;
}

int bind(lua_State* lua) {
    lua_settop(lua, RememberDynamic);
    luaL_checkstack(lua, RememberDynamic + 2, "IAS direct callbacks");
    for (int i = 1; i <= RememberDynamic; ++i) luaL_checktype(lua, i, LUA_TFUNCTION);
    for (int i = 1; i <= RememberDynamic; ++i) value(lua, i);
    lua_pushcclosure(lua, directStep, RememberDynamic);
    lua_insert(lua, 1);
    lua_pushcclosure(lua, directDisplay, RememberDynamic);
    return 2;
}

} // namespace

void installDirectHost(lua_State* lua) {
    lua_pushcfunction(lua, bind);
    lua_setglobal(lua, "IASPalBindDirectHost");
}

} // namespace ias::game
