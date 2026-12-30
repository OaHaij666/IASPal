#include "garment_kernels.hpp"

#include "../solver.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <exception>
#include <new>
extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

using Angles = std::array<double, 3>;
constexpr const char* ruleTag = "IASPal.GarmentRule.1";
constexpr double pi = 3.141592653589793238462643383279502884;
constexpr double radians = pi / 180.0;
constexpr double degrees = 180.0 / pi;

struct Axis {
    double firstScale = 1, secondScale = 1;
    unsigned secondAxis = 0, kind = 0;
    std::vector<Knot> knots;
};

struct Mapping {
    std::array<Axis, 3> axes;
    double influence = 1;
    int mode = 0;
    unsigned firstAxis = 0;
    bool dual = false;
};

double number(lua_State* lua, int table, lua_Integer index) {
    lua_rawgeti(lua, table, index);
    const double result = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return result;
}

Quat quaternion(lua_State* lua, int table, lua_Integer first) {
    return {number(lua, table, first), number(lua, table, first + 1),
            number(lua, table, first + 2), number(lua, table, first + 3)};
}

Angles angles(Quat q) {
    const auto [x, y, z, w] = q;
    const double r11 = 1 - 2 * (y*y + z*z);
    const double r21 = 2 * (x*y + w*z);
    const double r31 = 2 * (x*z - w*y);
    const double cy = std::sqrt(r11*r11 + r21*r21);
    double a = std::atan2(2 * (y*z + w*x), 1 - 2*(x*x + y*y));
    double b = std::atan2(-r31, cy);
    double c = std::atan2(r21, r11);
    if (cy < .000002) {
        a = std::atan2(-2 * (y*z - w*x), 1 - 2*(x*x + z*z));
        c = 0;
    } else {
        const double aa = a + (a > 0 ? -pi : pi);
        const double bb = (b >= 0 ? pi : -pi) - b;
        const double cc = c + (c > 0 ? -pi : pi);
        if (std::abs(aa) + std::abs(bb) + std::abs(cc) < std::abs(a) + std::abs(b) + std::abs(c)) {
            a = aa;
            b = bb;
            c = cc;
        }
    }
    return {a*degrees, b*degrees, c*degrees};
}

void output(lua_State* lua, int argument, const double* values, size_t count) {
    if (lua_isnoneornil(lua, argument) || !lua_toboolean(lua, argument)) {
        lua_createtable(lua, static_cast<int>(count), 0);
    } else {
        luaL_checktype(lua, argument, LUA_TTABLE);
        lua_pushvalue(lua, argument);
    }
    for (size_t i = 0; i < count; ++i) {
        lua_pushnumber(lua, values[i]);
        lua_rawseti(lua, -2, i + 1);
    }
}

int driverAngles(lua_State* lua) {
    for (int i = 1; i <= 3; ++i) luaL_checktype(lua, i, LUA_TTABLE);
    const auto offset = luaL_optinteger(lua, 5, 1);
    luaL_argcheck(lua, offset == 1 || offset == 4, 5, "expected quaternion offset 1 or 4");
    const auto source = quaternion(lua, 1, offset);
    const auto parent = quaternion(lua, 2, offset);
    const auto inverseNeutral = quaternion(lua, 3, 1);
    const auto result = angles(inverseNeutral * (parent.inverse() * source));
    output(lua, 4, result.data(), result.size());
    return 1;
}

Vec interpolate(const Axis& axis, double x) {
    const auto& points = axis.knots;
    if (axis.kind == 0) {
        // The legacy linear route walks in authored order. Repeated knot times
        // are valid here, and a tie chooses the first matching point interval.
        for (size_t i = 0; i < points.size(); ++i) {
            const auto& end = points[i];
            if (x <= end.angle) {
                if (i == 0) return end.value;
                const auto& start = points[i-1];
                const double t = (x - start.angle) / (end.angle - start.angle);
                return start.value + (end.value - start.value) * t;
            }
        }
        return points.back().value;
    }

    size_t lo = 0, hi = points.size() - 1;
    if (x <= points[lo].angle) return points[lo].value;
    if (x >= points[hi].angle) return points[hi].value;
    while (hi - lo > 1) {
        const size_t mid = (lo + hi) / 2;
        if (x < points[mid].angle) hi = mid;
        else lo = mid;
    }
    const auto& a = points[lo];
    const auto& b = points[hi];
    const double h = b.angle - a.angle;
    const double t = (x - a.angle) / h;
    const double eased = axis.kind == 4 ? t*t*t*(10 + t*(6*t - 15)) : t*t*(3 - 2*t);
    const Vec delta = a.value + (b.value - a.value) * eased;
    if (axis.kind == 1 || axis.kind == 4) return delta;
    const double left = h*t*std::pow(1-t,2);
    const double right = h*t*t*(t-1);
    return delta + a.tangent*left + b.tangent*right;
}

Quat mappedRotation(const Mapping& rule, const Angles& first, const Angles* second) {
    Vec sum;
    for (size_t i = rule.firstAxis; i < rule.axes.size(); ++i) {
        const auto& axis = rule.axes[i];
        auto xyz = interpolate(axis, first[i] * axis.firstScale);
        if (second) {
            const auto other = interpolate(axis, (*second)[axis.secondAxis] * axis.secondScale);
            const auto combine = [mode = rule.mode](double a, double b) {
                if (mode == 1) return std::max(a, b);
                if (mode == 3) return std::max(-180.0, std::min(180.0, a+b));
                return std::min(a, b);
            };
            xyz = {combine(xyz.x, other.x), combine(xyz.y, other.y), combine(xyz.z, other.z)};
        }
        sum = sum + xyz;
    }
    const auto [a,b,c] = (sum * radians) * .5;
    const double sx = std::sin(a), cx = std::cos(a);
    const double sy = std::sin(b), cy = std::cos(b);
    const double sz = std::sin(c), cz = std::cos(c);
    // Axis convention and composition order match the IAS Z * Y * X rule.
    const double i = -sz*sy, j = cz*sy, k = sz*cy, s = cz*cy;
    const Quat q{s*sx + i*cx, j*cx + k*sx, -j*sx + k*cx, s*cx - i*sx};
    if (!(rule.influence < 1)) return q;
    const double sign = q.w < 0 ? -1 : 1;
    const double angle = std::acos(std::min(1.0, std::abs(q.w)));
    if (angle < 1.e-8) return {};
    const double scale = sign * std::sin(rule.influence * angle) / std::sin(angle);
    return {scale*q.x, scale*q.y, scale*q.z, std::cos(rule.influence*angle)};
}

int evaluate(lua_State* lua) {
    const auto& rule = *static_cast<const Mapping*>(lua_touserdata(lua, lua_upvalueindex(1)));
    luaL_checktype(lua, 1, LUA_TTABLE);
    const Angles first{number(lua,1,1), number(lua,1,2), number(lua,1,3)};
    Angles second{};
    const bool useSecond = lua_toboolean(lua,2);
    if (useSecond) {
        luaL_argcheck(lua, rule.dual, 2, "rule has only one driver");
        luaL_checktype(lua, 2, LUA_TTABLE);
        second = {number(lua,2,1), number(lua,2,2), number(lua,2,3)};
    }
    const auto q = mappedRotation(rule, first, useSecond ? &second : nullptr);
    const double row[]{q.x, q.y, q.z, q.w};
    output(lua, 3, row, 4);
    return 1;
}

void parseAxis(lua_State* lua, int source, Axis& axis, bool curves, bool dual) {
    axis.firstScale = number(lua, source, 1);
    if (dual) {
        axis.secondScale = number(lua, source, 2);
        lua_rawgeti(lua, source, 3);
        const auto second = luaL_checkinteger(lua, -1);
        if (second < 1 || second > 3) luaL_error(lua, "invalid second garment axis");
        axis.secondAxis = static_cast<unsigned>(second - 1);
        lua_pop(lua, 1);
    }
    if (curves) {
        lua_rawgeti(lua, source, 5);
        const auto kind = lua_toboolean(lua, -1) ? luaL_checkinteger(lua,-1) : 0;
        if (kind < 0 || kind > 4) luaL_error(lua, "invalid garment interpolation");
        axis.kind = static_cast<unsigned>(kind);
        lua_pop(lua, 1);
    }

    const int points = lua_gettop(lua) + 1;
    lua_rawgeti(lua, source, 4);
    luaL_checktype(lua, points, LUA_TTABLE);
    const auto count = lua_rawlen(lua, points);
    if (!count) luaL_error(lua, "empty garment curve");
    axis.knots.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        lua_rawgeti(lua, points, i + 1);
        const int row = lua_gettop(lua);
        luaL_checktype(lua, row, LUA_TTABLE);
        axis.knots.push_back({number(lua,row,1), {number(lua,row,2),number(lua,row,3),number(lua,row,4)}, {}});
        lua_pop(lua, 1);
    }
    lua_pop(lua, 1);

    if (axis.kind == 2 || axis.kind == 3) {
        lua_rawgeti(lua, source, 6);
        const int tangents = lua_gettop(lua);
        luaL_checktype(lua, tangents, LUA_TTABLE);
        if (lua_rawlen(lua, tangents) != count) luaL_error(lua, "missing garment tangents");
        for (size_t i = 0; i < count; ++i) {
            lua_rawgeti(lua, tangents, i + 1);
            const int row = lua_gettop(lua);
            luaL_checktype(lua, row, LUA_TTABLE);
            axis.knots[i].tangent = {number(lua,row,1),number(lua,row,2),number(lua,row,3)};
            lua_pop(lua, 1);
        }
        lua_pop(lua, 1);
    }
}

int destroy(lua_State* lua) {
    static_cast<Mapping*>(luaL_checkudata(lua, 1, ruleTag))->~Mapping();
    return 0;
}

int bindRule(lua_State* lua) {
    luaL_checktype(lua, 1, LUA_TTABLE);
    const bool curves = lua_toboolean(lua, 2);
    const auto first = luaL_optinteger(lua,3,1);
    luaL_argcheck(lua, first >= 1 && first <= 4, 3, "invalid first garment axis");
    auto* program = new (lua_newuserdatauv(lua, sizeof(Mapping), 0)) Mapping;
    luaL_setmetatable(lua, ruleTag);
    const int mappingIndex = lua_gettop(lua);
    program->firstAxis = static_cast<unsigned>(first - 1);

    lua_getfield(lua, 1, "mode");
    if (lua_type(lua,-1) == LUA_TNUMBER) {
        const auto mode = lua_tonumber(lua,-1);
        if (mode == 1 || mode == 3) program->mode = static_cast<int>(mode);
    }
    lua_pop(lua,1);
    lua_getfield(lua,1,"influence");
    if (lua_toboolean(lua,-1)) program->influence = luaL_checknumber(lua,-1);
    lua_pop(lua,1);
    lua_getfield(lua,1,"inputs");
    luaL_checktype(lua,-1,LUA_TTABLE);
    lua_rawgeti(lua,-1,2);
    program->dual = lua_toboolean(lua,-1);
    lua_pop(lua,2);

    lua_getfield(lua,1,"axes");
    const int axes = lua_gettop(lua);
    luaL_checktype(lua,axes,LUA_TTABLE);
    if (lua_rawlen(lua,axes) != program->axes.size()) return luaL_error(lua,"invalid garment axis count");
    bool failed = false;
    try {
        for (size_t i = program->firstAxis; i < program->axes.size(); ++i) {
            lua_rawgeti(lua,axes,i+1);
            const int axis = lua_gettop(lua);
            luaL_checktype(lua,axis,LUA_TTABLE);
            parseAxis(lua,axis,program->axes[i],curves,program->dual);
            lua_pop(lua,1);
        }
    } catch (const std::exception& e) {
        lua_pushstring(lua,e.what());
        failed = true;
    }
    if (failed) return lua_error(lua);
    lua_settop(lua,mappingIndex);
    lua_pushcclosure(lua,evaluate,1);
    return 1;
}

} // namespace

void installGarmentKernels(lua_State* lua) {
    if (luaL_newmetatable(lua, ruleTag)) {
        lua_pushcfunction(lua, destroy);
        lua_setfield(lua, -2, "__gc");
    }
    lua_pop(lua, 1);
    const luaL_Reg api[]{
        {"driverAngles", driverAngles},
        {"bindRule", bindRule},
        {nullptr, nullptr}
    };
    luaL_newlib(lua, api);
    lua_setglobal(lua, "IASPalGarmentKernels");
}

} // namespace ias::game
