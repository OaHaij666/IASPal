#include "clock_kernels.hpp"

#include <algorithm>
#include <cmath>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

constexpr double clockTolerance = 1.e-7;
} // namespace

LiveClock liveClock(double remainder, double dt, double fixed)
{
    const double ticks = dt / fixed;
    const double budget = remainder + ticks;
    const double steps = std::max(1., std::floor(budget + clockTolerance));
    const double ratio = std::max(.001, ticks / steps);
    return {steps, std::max(0., budget - steps), std::abs(ratio - 1) < clockTolerance ? 0. : ratio};
}

ContactClock contactClock(double carry, double dt, double fixed, bool guarded, bool priorNear)
{
    const double time = carry + dt;
    double steps = std::max(0., std::floor(time / fixed + clockTolerance));
    const bool nearTick = std::abs(dt - fixed) <= fixed * .125;
    const bool borrow = steps == 0 && !guarded && nearTick && priorNear && time >= fixed * .875;
    if (borrow)
        steps = 1;
    return {steps, time - steps * fixed, nearTick, borrow};
}

namespace {
lua_Integer stepCount(lua_State* lua, double steps)
{
    lua_Integer result;
    if (!lua_numbertointeger(steps, &result))
        return luaL_error(lua, "IAS step count is out of range");
    return result;
}

int live(lua_State* lua)
{
    const auto remainder = luaL_checknumber(lua, 1);
    const auto dt = luaL_checknumber(lua, 2);
    const auto fixed = luaL_checknumber(lua, 3);
    const auto clock = liveClock(remainder, dt, fixed);
    lua_pushinteger(lua, stepCount(lua, clock.steps));
    lua_pushnumber(lua, clock.remainder);
    if (clock.ratio == 0)
        lua_pushnil(lua);
    else
        lua_pushnumber(lua, clock.ratio);
    return 3;
}

void pushFirstFraction(lua_State* lua, double steps, double carry, double dt, double fixed, bool borrow)
{
    if (steps <= 0) {
        lua_pushnil(lua);
        return;
    }
    const double fraction = (fixed - carry) / dt;
    lua_pushnumber(lua, borrow ? fraction : std::min(1., fraction));
}

int contact(lua_State* lua)
{
    const auto carry = luaL_checknumber(lua, 1);
    const auto dt = luaL_checknumber(lua, 2);
    const auto fixed = luaL_checknumber(lua, 3);
    // Borrow one tick only when rendering near the authored rate for two frames.
    // Preserve the signed remainder so the next frame pays back the advance.
    const auto clock = contactClock(carry, dt, fixed, lua_toboolean(lua, 4), lua_toboolean(lua, 5));
    lua_pushinteger(lua, stepCount(lua, clock.steps));
    lua_pushnumber(lua, clock.remainder);
    lua_pushboolean(lua, clock.nearTick);
    pushFirstFraction(lua, clock.steps, carry, dt, fixed, clock.borrowed);
    return 4;
}

int ordinary(lua_State* lua)
{
    const auto carry = luaL_checknumber(lua, 1);
    const auto dt = luaL_checknumber(lua, 2);
    const auto fixed = luaL_checknumber(lua, 3);
    const double time = carry + dt;
    const double steps = std::floor(time / fixed + clockTolerance);
    lua_pushinteger(lua, stepCount(lua, steps));
    lua_pushnumber(lua, std::max(0., time - steps*fixed));
    pushFirstFraction(lua, steps, carry, dt, fixed, false);
    return 3;
}

} // namespace

void installClockKernels(lua_State* lua)
{
    static const luaL_Reg kernels[] = {
        {"live", live},
        {"contact", contact},
        {"ordinary", ordinary},
        {nullptr, nullptr}
    };
    luaL_newlib(lua, kernels);
    lua_setglobal(lua, "IASPalClockKernels");
}

} // namespace ias::game
