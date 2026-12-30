#include "contact_clock_host.hpp"
#include "clock_kernels.hpp"

#include <algorithm>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

constexpr int state = 1, dtArg = 2, scope = 3, pose = 4, previous = 5, fixedArg = 6;
constexpr auto callbacks = lua_upvalueindex(1);

int get(lua_State* lua, int table, const char* key) {
    lua_getfield(lua, table, key);
    return lua_gettop(lua);
}

bool truth(lua_State* lua, int table, const char* key) {
    const bool value = lua_toboolean(lua, get(lua, table, key));
    lua_pop(lua, 1);
    return value;
}

double number(lua_State* lua, int table, const char* key) {
    const double value = luaL_checknumber(lua, get(lua, table, key));
    lua_pop(lua, 1);
    return value;
}

void store(lua_State* lua, int table, const char* key, int index) {
    lua_pushvalue(lua, index);
    lua_setfield(lua, table, key);
}

void setInteger(lua_State* lua, int table, const char* key, int value) {
    lua_pushinteger(lua, value);
    lua_setfield(lua, table, key);
}

void setNumber(lua_State* lua, int table, const char* key, double value) {
    lua_pushnumber(lua, value);
    lua_setfield(lua, table, key);
}

// Match Lua's `a == b` here, including when both history buffers are nil.
bool equalFields(lua_State* lua, int table, const char* a, const char* b) {
    const int first = get(lua, table, a);
    const bool equal = lua_rawequal(lua, first, get(lua, table, b));
    lua_pop(lua, 2);
    return equal;
}

int profile(lua_State* lua, int solver) {
    get(lua, solver, "profiles");
    lua_rawgeti(lua, -1, 1);
    lua_remove(lua, -2);
    return lua_gettop(lua);
}

int interpolate(lua_State* lua, double fraction) {
    if (!truth(lua, state, "subA")) {
        get(lua, callbacks, "reserve");
        lua_pushvalue(lua, state);
        lua_pushvalue(lua, pose);
        lua_call(lua, 2, 0);
    }
    get(lua, callbacks, "interpolate");
    get(lua, state, "poseGroups");
    lua_pushvalue(lua, previous);
    lua_pushvalue(lua, pose);
    lua_pushnumber(lua, fraction);
    get(lua, state, equalFields(lua, state, "lastFixed", "subA") ? "subB" : "subA");
    lua_call(lua, 5, 1);
    return lua_gettop(lua);
}

void writeDisplay(lua_State* lua, int solved) {
    get(lua, callbacks, "write");
    lua_pushvalue(lua, state);
    lua_pushvalue(lua, pose);
    lua_pushvalue(lua, solved);
    lua_call(lua, 3, 0);
}

void componentTick(lua_State* lua, int solver, int tick, bool intermediate) {
    get(lua, callbacks, "tick");
    lua_pushvalue(lua, solver);
    lua_pushvalue(lua, scope);
    lua_pushinteger(lua, tick);
    lua_pushboolean(lua, intermediate);
    lua_call(lua, 4, 0);
}

void stepLive(lua_State* lua, int sim, double dt, double fixed) {
    const auto clock = liveClock(number(lua, state, "liveRemainder"), dt, fixed);
    const auto steps = static_cast<int>(clock.steps);
    setInteger(lua, state, "ticks", steps);
    setNumber(lua, state, "liveRemainder", clock.remainder);
    const int oldRatio = get(lua, sim, "ratio");
    if (clock.ratio == 0)
        lua_pushnil(lua);
    else
        lua_pushnumber(lua, clock.ratio);
    const int ratio = lua_gettop(lua);
    if (!lua_rawequal(lua, oldRatio, ratio)) {
        store(lua, sim, "ratio", ratio);
        const int rows = get(lua, profile(lua, sim), "chains");
        for (lua_Integer i = 1, count = lua_rawlen(lua, rows); i <= count; ++i) {
            lua_rawgeti(lua, rows, i);
            store(lua, lua_gettop(lua), "timeRatio", ratio);
            lua_pop(lua, 1);
        }
    }
    lua_settop(lua, sim);
    const int swing = get(lua, sim, "swing");
    for (int i = 1; i <= steps; ++i) {
        const int input = i == steps ? pose : interpolate(lua, static_cast<double>(i) / steps);
        if (lua_toboolean(lua, swing)) {
            lua_pushvalue(lua, swing);
            lua_pushvalue(lua, input);
            if (i == steps)
                get(lua, state, "sampledCols");
            else
                lua_pushboolean(lua, false);
            lua_call(lua, 2, 1);
        } else {
            get(lua, callbacks, "step");
            lua_pushvalue(lua, sim);
            lua_pushvalue(lua, input);
            lua_pushboolean(lua, false);
            lua_pushboolean(lua, false);
            lua_call(lua, 4, 1);
        }
        store(lua, state, "lastFixed", input);
        if (i == steps) {
            store(lua, state, "previous", pose);
            writeDisplay(lua, lua_gettop(lua));
        }
        lua_settop(lua, swing);
    }
}

int stepContact(lua_State* lua) {
    luaL_checkstack(lua, 24, "IAS contact clock");
    lua_settop(lua, fixedArg);
    const auto dt = luaL_checknumber(lua, dtArg);
    const auto fixed = luaL_checknumber(lua, fixedArg);
    const auto carry = number(lua, state, "acc");
    const int definition = get(lua, state, "def");
    const int garment = get(lua, state, "garment");
    const int lastFixed = get(lua, state, "lastFixed");
    const bool aligned = dt == fixed && carry == 0 && lua_rawequal(lua, lastFixed, previous) &&
        lua_toboolean(lua, scope) && truth(lua, scope, "components") && truth(lua, definition, "links") &&
        lua_toboolean(lua, garment) && truth(lua, garment, "allStream");
    lua_settop(lua, fixedArg);

    if (aligned) {
        get(lua, callbacks, "follow");
        lua_pushvalue(lua, state);
        lua_pushvalue(lua, pose);
        lua_pushvalue(lua, scope);
        lua_call(lua, 3, 1);
        if (lua_toboolean(lua, -1)) {
            writeDisplay(lua, get(lua, state, "shown"));
            return 0;
        }
        lua_pop(lua, 1);
    }
    const int sim = get(lua, state, "sim");
    if (lua_toboolean(lua, sim) && truth(lua, sim, "live")) {
        stepLive(lua, sim, dt, fixed);
        return 0;
    }

    const bool guarded = truth(lua, get(lua, state, "clockGuard"), "fixed");
    lua_pop(lua, 1);
    const auto clock = contactClock(carry, dt, fixed, guarded, truth(lua, state, "nearTick"));
    const auto steps = static_cast<int>(clock.steps);
    setNumber(lua, state, "acc", clock.remainder);
    lua_pushboolean(lua, clock.nearTick);
    lua_setfield(lua, state, "nearTick");
    setInteger(lua, state, "ticks", steps);

    const int simProfile = profile(lua, sim);
    const int display = get(lua, state, "display");
    const int displayProfile = profile(lua, display);
    setInteger(lua, displayProfile, "frameRounds", steps > 0 ? 1 : 2);
    for (int j = 1; j <= steps; ++j) {
        double fraction = (fixed * j - carry) / dt;
        if (!clock.borrowed)
            fraction = std::min(1., fraction);
        const int input = fraction == 1 ? pose : interpolate(lua, fraction);
        setInteger(lua, simProfile, "frameRounds", j == steps ? 1 : 2);
        componentTick(lua, sim, j, j < steps || !lua_rawequal(lua, input, pose));
        get(lua, callbacks, "step");
        lua_pushvalue(lua, sim);
        lua_pushvalue(lua, input);
        lua_pushboolean(lua, false);
        lua_pushboolean(lua, true);
        lua_pushboolean(lua, j < steps - 1);
        lua_call(lua, 5, 1);
        const int solved = lua_gettop(lua);
        if (j >= steps - 1) {
            const int prior = get(lua, state, "prior");
            const int current = get(lua, state, "current");
            get(lua, callbacks, "localize");
            lua_pushvalue(lua, state);
            lua_pushvalue(lua, input);
            lua_pushvalue(lua, solved);
            get(lua, state, "older");
            lua_call(lua, 4, 1);
            lua_setfield(lua, state, "current");
            store(lua, state, "older", prior);
            store(lua, state, "prior", current);
        }
        store(lua, state, "lastFixed", input);
        lua_settop(lua, displayProfile);
    }
    store(lua, state, "previous", pose);
    double phase = clock.remainder / fixed;
    const bool borrowedHistory = phase < -1.e-7 && truth(lua, state, "prior");
    if (borrowedHistory)
        phase += 1;

    get(lua, callbacks, "world");
    lua_pushvalue(lua, state);
    lua_pushvalue(lua, pose);
    get(lua, state, borrowedHistory ? "older" : "prior");
    get(lua, state, borrowedHistory ? "prior" : "current");
    lua_pushnumber(lua, phase);
    lua_call(lua, 5, 1);
    const int shown = lua_gettop(lua);

    componentTick(lua, display, 10, false);
    get(lua, callbacks, "display");
    lua_pushvalue(lua, display);
    lua_pushvalue(lua, pose);
    lua_pushvalue(lua, shown);
    lua_pushboolean(lua, false);
    if (lua_rawequal(lua, pose, get(lua, state, "lastFixed"))) {
        lua_pop(lua, 1);
        lua_pushvalue(lua, sim);
    } else {
        lua_pop(lua, 1);
        lua_pushboolean(lua, false);
    }
    lua_pushnumber(lua, dt);
    lua_call(lua, 6, 1);
    writeDisplay(lua, lua_gettop(lua));

    if (aligned) {
        const int fixedGroup = get(lua, simProfile, "whole");
        const int output = get(lua, displayProfile, "whole");
        if (lua_toboolean(lua, fixedGroup) && lua_toboolean(lua, output) && truth(lua, output, "outputMap") &&
            !truth(lua, output, "borrowed") && !truth(lua, fixedGroup, "borrowed")) {
            int completed = get(lua, scope, "completed");
            if (!lua_toboolean(lua, completed)) {
                lua_pop(lua, 1);
                lua_newtable(lua);
                completed = lua_gettop(lua);
                store(lua, scope, "completed", completed);
            }
            get(lua, output, "signature");
            lua_pushvalue(lua, state);
            lua_rawset(lua, completed);
        }
    }
    return 0;
}

int bind(lua_State* lua) {
    luaL_checktype(lua, 1, LUA_TTABLE);
    lua_pushvalue(lua, 1);
    lua_pushcclosure(lua, stepContact, 1);
    return 1;
}

} // namespace

void installContactClockHost(lua_State* lua) {
    lua_pushcfunction(lua, bind);
    lua_setglobal(lua, "IASPalBindContactClock");
}
} // namespace ias::game
