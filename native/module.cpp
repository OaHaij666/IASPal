// The loader supplies a validated IAS definition and flat numeric rows. No
// engine objects or references to per-frame Lua memory survive these calls.
#include "lua_points.h"
#include <cmath>
#include <stdexcept>
extern "C" {
#include <lauxlib.h>
#include <lua.h>
}
namespace {
using namespace ias;
constexpr const char *tag = "IASPal.Physics.1";
struct Handle {
    Solver *solver;
};
int release(lua_State *L) {
    auto *h = static_cast<Handle *>(luaL_checkudata(L, 1, tag));
    delete h->solver;
    h->solver = nullptr;
    return 0;
}
int bind(lua_State *L) {
    lua_settop(L, 1);
    luaL_checkstack(L, 24, "IAS profile");
    auto *h = static_cast<Handle *>(lua_newuserdatauv(L, sizeof(Handle), 0));
    h->solver = nullptr;
    luaL_setmetatable(L, tag);
    try {
        h->solver = bindLuaPointSolver(L, 1).release();
        return 1;
    } catch (const std::exception &e) {
        delete h->solver;
        h->solver = nullptr;
        lua_pushnil(L);
        lua_pushstring(L, e.what());
        return 2;
    }
}
double scalar(lua_State *L, int k) {
    if (lua_rawgeti(L, -1, k) != LUA_TNUMBER)
        luaL_error(L, "expected numeric input");
    double x = lua_tonumber(L, -1);
    lua_pop(L, 1);
    if (!std::isfinite(x))
        luaL_error(L, "nonfinite pose input");
    return x;
}
int step(lua_State *L) {
    auto *h = static_cast<Handle *>(luaL_checkudata(L, 1, tag));
    if (!h->solver)
        return luaL_error(L, "closed IAS solver");
    auto &s = *h->solver;
    luaL_checktype(L, 2, LUA_TTABLE);
    luaL_checktype(L, 3, LUA_TTABLE);
    const auto dt = luaL_checknumber(L, 4);
    if (!(dt >= 0 && std::isfinite(dt)))
        return luaL_error(L, "invalid frame time");
    for (auto id : s.read) {
        if (lua_rawgeti(L, 2, id) != LUA_TTABLE)
            return luaL_error(L, "missing input bone %d", int(id));
        s.input[id] = {{scalar(L, 1), scalar(L, 2), scalar(L, 3)},
                       {scalar(L, 4), scalar(L, 5), scalar(L, 6), scalar(L, 7)}};
        lua_pop(L, 1);
    }
    auto status = s.step(dt, lua_toboolean(L, 5));
    for (auto &b : s.bones) {
        auto &p = s.output[b.id];
        if (lua_rawgeti(L, 3, b.id) != LUA_TTABLE) {
            lua_pop(L, 1);
            lua_createtable(L, 7, 0);
            lua_pushvalue(L, -1);
            lua_rawseti(L, 3, b.id);
        }
        int k = 0;
        for (double x : {p.p.x, p.p.y, p.p.z, p.q.x, p.q.y, p.q.z, p.q.w}) {
            if (!std::isfinite(x))
                return luaL_error(L, "nonfinite solver output");
            lua_pushnumber(L, x);
            lua_rawseti(L, -2, ++k);
        }
        lua_pop(L, 1);
    }
    lua_pushinteger(L, status.ticks);
    lua_pushboolean(L, status.reset);
    return 2;
}
} // namespace
#ifdef _WIN32
#define IAS_EXPORT __declspec(dllexport)
#else
#define IAS_EXPORT __attribute__((visibility("default")))
#endif
extern "C" IAS_EXPORT int luaopen_ias_physics(lua_State *L) {
    luaL_newmetatable(L, tag);
    lua_pushcfunction(L, release);
    lua_setfield(L, -2, "__gc");
    lua_pop(L, 1);
    const luaL_Reg api[] = {{"bind", bind}, {"step", step}, {nullptr, nullptr}};
    luaL_newlib(L, api);
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "abi");
    return 1;
}
