// The ordinary and contact solvers keep previous/current display samples in
// chain-local coordinates. Preserve Lua row identity for private branches.
#include "anchor_kernels.hpp"
#include "../solver.h"

#include <array>
#include <cmath>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

double number(lua_State* lua, int table, int index) {
    lua_rawgeti(lua, table, index);
    const auto value = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

bool field(lua_State* lua, int table, const char* name) {
    lua_getfield(lua, table, name);
    const bool value = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return value;
}

bool entry(lua_State* lua, int table, lua_Integer key) {
    if (!table)
        return false;
    lua_rawgeti(lua, table, key);
    const bool value = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return value;
}

int tableField(lua_State* lua, int index, const char* key) {
    lua_getfield(lua, index, key);
    if (lua_istable(lua, -1))
        return lua_gettop(lua);
    lua_pop(lua, 1);
    return 0;
}

lua_Integer key(lua_State* lua, int table, int offset) {
    lua_rawgeti(lua, table, offset);
    const auto id = luaL_checkinteger(lua, -1);
    lua_pop(lua, 1);
    return id;
}

int pushRow(lua_State* lua, int table, lua_Integer id) {
    lua_rawgeti(lua, table, id);
    luaL_checktype(lua, -1, LUA_TTABLE);
    return lua_gettop(lua);
}

int outputRow(lua_State* lua, int table, lua_Integer id) {
    lua_rawgeti(lua, table, id);
    if (!lua_toboolean(lua, -1)) {
        lua_pop(lua, 1);
        lua_createtable(lua, 7, 0);
        lua_pushvalue(lua, -1);
        lua_rawseti(lua, table, id);
    }
    luaL_checktype(lua, -1, LUA_TTABLE);
    return lua_gettop(lua);
}

Vec point(lua_State* lua, int row) {
    return {number(lua, row, 1), number(lua, row, 2), number(lua, row, 3)};
}

Quat rotation(lua_State* lua, int row) {
    return {number(lua, row, 4), number(lua, row, 5), number(lua, row, 6), number(lua, row, 7)};
}

Pose pose(lua_State* lua, int row) {
    return {point(lua, row), rotation(lua, row)};
}

void writeNumber(lua_State* lua, int row, int index, double value) {
    lua_pushnumber(lua, value);
    lua_rawseti(lua, row, index);
}

void writePoint(lua_State* lua, int row, Vec p) {
    writeNumber(lua, row, 1, p.x);
    writeNumber(lua, row, 2, p.y);
    writeNumber(lua, row, 3, p.z);
}

void writeRotation(lua_State* lua, int row, Quat q) {
    writeNumber(lua, row, 4, q.x);
    writeNumber(lua, row, 5, q.y);
    writeNumber(lua, row, 6, q.z);
    writeNumber(lua, row, 7, q.w);
}

void positionOnly(lua_State* lua, int row) {
    lua_pushnil(lua);
    lua_rawseti(lua, row, 4);
}

Vec transformPoint(Vec origin, Quat rotation, Vec point) {
    const auto [i, j, k, w] = rotation;
    const auto [x, y, z] = point;
    const auto [a, b, c] = Vec{i, j, k}.cross(point) * 2;
    // Do not reassociate the translation with the quaternion rotation.
    return {origin.x + x + w*a + j*c - k*b, origin.y + y + w*b + k*a - i*c, origin.z + z + w*c + i*b - j*a};
}

struct Matrix {
    explicit Matrix(Quat q) {
        const auto [x, y, z, w] = q;
        const double xx = 2*x*x, yy = 2*y*y, zz = 2*z*z;
        const double xy = 2*x*y, xz = 2*x*z, yz = 2*y*z;
        const double wx = 2*w*x, wy = 2*w*y, wz = 2*w*z;
        rows = {Vec{1-yy-zz, xy-wz, xz+wy}, Vec{xy+wz, 1-xx-zz, yz-wx}, Vec{xz-wy, yz+wx, 1-xx-yy}};
    }

    Vec local(Vec value) const {
        const auto [x, y, z] = value;
        return {rows[0].x*x + rows[1].x*y + rows[2].x*z,
                rows[0].y*x + rows[1].y*y + rows[2].y*z,
                rows[0].z*x + rows[1].z*y + rows[2].z*z};
    }
    Vec world(Vec p, Vec value) const {
        const auto [x, y, z] = value;
        return {p.x + rows[0].x*x + rows[0].y*y + rows[0].z*z,
                p.y + rows[1].x*x + rows[1].y*y + rows[1].z*z,
                p.z + rows[2].x*x + rows[2].y*y + rows[2].z*z};
    }

    std::array<Vec, 3> rows;
};

Pose displayAnchor(lua_State* lua, int nodes, int poses, int solved) {
    const int top = lua_gettop(lua);
    lua_getfield(lua, nodes, "root");
    const auto root = luaL_checkinteger(lua, -1);
    lua_pop(lua, 1);
    auto anchor = pose(lua, pushRow(lua, poses, root));
    lua_getfield(lua, nodes, "attach");
    if (lua_toboolean(lua, -1)) {
        const auto attach = luaL_checkinteger(lua, -1);
        const auto source = pose(lua, pushRow(lua, poses, attach));
        const auto target = pose(lua, pushRow(lua, solved, attach));
        const auto delta = target.q * source.q.inverse();
        const int deltaRow = tableField(lua, nodes, "delta");
        const int frame = tableField(lua, nodes, "frame");
        if (!deltaRow || !frame)
            luaL_error(lua, "missing IAS attachment scratch");
        // Both solvers' attachedPose rotate first, then add translation.
        anchor = {target.p + delta.rotate(anchor.p - source.p), delta * anchor.q};
        writeRotation(lua, deltaRow, delta);
        writePoint(lua, frame, anchor.p);
        writeRotation(lua, frame, anchor.q);
    }
    lua_settop(lua, top);
    return anchor;
}

bool selectedPosition(lua_State* lua, int positions, lua_Integer id) {
    if (!positions)
        return false;
    lua_rawgeti(lua, positions, id);
    lua_pushinteger(lua, 1);
    const bool selected = lua_rawequal(lua, -2, -1);
    lua_pop(lua, 2);
    return selected;
}

Vec mix(Vec old, Vec current, double phase) {
    return old + (current - old) * phase;
}

void blendPose(lua_State* lua, int output, int prior, int current, double phase) {
    const auto p = mix(point(lua, prior), point(lua, current), phase);
    writePoint(lua, output, p);
    if (!entry(lua, current, 4)) {
        positionOnly(lua, output);
        return;
    }
    auto [x,y,z,w] = rotation(lua, prior);
    auto [i,j,k,s] = rotation(lua, current);
    if (x*i + y*j + z*k + w*s < 0) {
        i=-i; j=-j; k=-k; s=-s;
    }
    x += phase*(i-x);
    y += phase*(j-y);
    z += phase*(k-z);
    w += phase*(s-w);
    const auto norm = 1/std::sqrt(x*x + y*y + z*z + w*w);
    writeRotation(lua, output, {x*norm,y*norm,z*norm,w*norm});
}

void copyPose(lua_State* lua, int output, int input) {
    if (!lua_rawequal(lua, output, input)) {
        for (int i = 1; i <= 7; ++i) {
            lua_rawgeti(lua, input, i);
            lua_rawseti(lua, output, i);
        }
    }
}

int anchorLocal(lua_State* lua) {
    lua_settop(lua, 5);
    luaL_checktype(lua, 1, LUA_TTABLE);
    luaL_checktype(lua, 2, LUA_TTABLE);
    luaL_checktype(lua, 3, LUA_TTABLE);
    if (!lua_toboolean(lua, 4)) {
        lua_newtable(lua);
        lua_replace(lua, 4);
    }
    luaL_checktype(lua, 4, LUA_TTABLE);
    int groups = lua_toboolean(lua, 5) ? 5 : 0;
    if (!groups && lua_rawequal(lua, 3, 4))
        groups = tableField(lua, 1, "reverseAnchors");
    if (!groups)
        groups = tableField(lua, 1, "anchors");
    if (!groups)
        return luaL_error(lua, "missing IAS anchor groups");
    const bool samples = field(lua, 1, "positionSamples");
    const bool exact = samples && !field(lua, 1, "sampleSources");
    const int locals = tableField(lua, 1, "localNodes");
    const int top = lua_gettop(lua);
    for (lua_Integer n = 1; lua_rawgeti(lua, groups, n) != LUA_TNIL; ++n) {
        const int nodes = lua_gettop(lua);
        const auto a = displayAnchor(lua, nodes, 2, 3);
        const auto inv = a.q.inverse();
        const Matrix mat(a.q);
        const int positions = exact ? 0 : tableField(lua, nodes, "positions");
        const int nodeTop = lua_gettop(lua);
        const auto count = static_cast<lua_Integer>(lua_rawlen(lua, nodes));
        for (lua_Integer i = 1; i <= count; ++i) {
            const auto id = key(lua, nodes, static_cast<int>(i));
            const int src = pushRow(lua, 3, id);
            const int dst = outputRow(lua, 4, id);
            if (entry(lua, locals, id)) {
                copyPose(lua, dst, src);
            } else {
                const auto dp = point(lua, src) - a.p;
                const bool onlyExact = exact || selectedPosition(lua, positions, id);
                if (!onlyExact && !samples && entry(lua, src, 4)) {
                    const auto q = inv * rotation(lua, src);
                    writePoint(lua, dst, transformPoint({}, inv, dp));
                    writeRotation(lua, dst, q);
                } else {
                    writePoint(lua, dst, onlyExact ? transformPoint({}, inv, dp) : mat.local(dp));
                    positionOnly(lua, dst);
                }
            }
            lua_settop(lua, nodeTop);
        }
        lua_settop(lua, top);
    }
    lua_pushvalue(lua, 4);
    return 1;
}

void relativeWorld(lua_State* lua, int nodes, int relative, int out, bool prior, double phase) {
    const int top = lua_gettop(lua);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, nodes));
    for (lua_Integer i = 1; i <= count; ++i) {
        const auto id = key(lua, nodes, static_cast<int>(i));
        if (prior && phase != 0) {
            const auto dst = pushRow(lua, relative, i);
            const auto old = pushRow(lua, 3, id);
            const auto current = pushRow(lua, 4, id);
            blendPose(lua, dst, old, current, phase);
            lua_pushvalue(lua, dst);
        } else {
            lua_rawgeti(lua, prior ? 3 : 4, id);
        }
        lua_rawseti(lua, out, id);
        lua_settop(lua, top);
    }
}

int anchorWorld(lua_State* lua) {
    lua_settop(lua, 5);
    luaL_checktype(lua, 1, LUA_TTABLE);
    luaL_checktype(lua, 2, LUA_TTABLE);
    luaL_checktype(lua, 4, LUA_TTABLE);
    const bool prior = lua_toboolean(lua, 3);
    const auto phase = luaL_checknumber(lua, 5);
    const auto lead = phase + 1./3;
    const auto out = tableField(lua, 1, "shown");
    const auto groups = tableField(lua, 1, "anchors");
    if (!out || !groups)
        return luaL_error(lua, "missing IAS anchor display state");
    const bool samples = field(lua, 1, "positionSamples");
    const bool exact = samples && !field(lua, 1, "sampleSources");
    const int display = tableField(lua, 1, "display");
    const int collisions = display ? tableField(lua, display, "collisionNodes") : 0;
    const int scratch = prior && !samples ? tableField(lua, 1, "blendScratch") : 0;
    const int top = lua_gettop(lua);
    for (lua_Integer n = 1; lua_rawgeti(lua, groups, n) != LUA_TNIL; ++n) {
        const int nodes = lua_gettop(lua);
        const int relative = tableField(lua, nodes, "relative");
        if (relative) {
            relativeWorld(lua, nodes, relative, out, prior, phase);
        } else {
            const auto a = displayAnchor(lua, nodes, 2, out);
            const Matrix mat(a.q);
            const int positions = exact ? 0 : tableField(lua, nodes, "positions");
            const int nodeTop = lua_gettop(lua);
            const auto count = static_cast<lua_Integer>(lua_rawlen(lua, nodes));
            for (lua_Integer i = 1; i <= count; ++i) {
                const auto id = key(lua, nodes, static_cast<int>(i));
                const int src = pushRow(lua, 4, id);
                const int dst = outputRow(lua, out, id);
                const bool onlyExact = exact || selectedPosition(lua, positions, id);
                if (!onlyExact && !samples && entry(lua, src, 4)) {
                    int row = src;
                    if (prior) {
                        if (!scratch)
                            return luaL_error(lua, "missing IAS blend scratch");
                        blendPose(lua, scratch, pushRow(lua, 3, id), src, entry(lua, collisions, id) ? lead : phase);
                        row = scratch;
                    }
                    const auto q = a.q * rotation(lua, row);
                    writePoint(lua, dst, transformPoint(a.p, a.q, point(lua, row)));
                    writeRotation(lua, dst, q);
                } else {
                    auto p = point(lua, src);
                    if (prior)
                        p = mix(point(lua, pushRow(lua, 3, id)), p, lead);
                    writePoint(lua, dst, onlyExact ? transformPoint(a.p, a.q, p) : mat.world(a.p, p));
                    positionOnly(lua, dst);
                }
                lua_settop(lua, nodeTop);
            }
        }
        lua_settop(lua, top);
    }
    lua_pushvalue(lua, out);
    return 1;
}

} // namespace

void installAnchorKernels(lua_State* lua) {
    const luaL_Reg kernels[] = {{"anchorLocal", anchorLocal}, {"anchorWorld", anchorWorld}, {nullptr, nullptr}};
    luaL_newlib(lua, kernels);
    lua_setglobal(lua, "IASPalAnchorKernels");
}

} // namespace ias::game
