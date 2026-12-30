// The point and swept-contact solvers use identical strip frame publication.
// The scheduler still owns its sample, particle and provisional frame tables.
#include "strip_frame_kernels.hpp"
#include "../solver.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

double number(lua_State *lua, int table, int index) {
    lua_rawgeti(lua, table, index);
    const auto value = lua_tonumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

double field(lua_State *lua, int table, const char *key) {
    lua_getfield(lua, table, key);
    const auto value = lua_tonumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

bool flag(lua_State *lua, int table, const char *key) {
    lua_getfield(lua, table, key);
    const bool value = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return value;
}

lua_Integer index(lua_State *lua, int table, int offset) {
    lua_rawgeti(lua, table, offset);
    const auto value = lua_tointeger(lua, -1);
    lua_pop(lua, 1);
    return value;
}

void setNumber(lua_State *lua, int table, int index, double value) {
    lua_pushnumber(lua, value);
    lua_rawseti(lua, table, index);
}

Vec vector(lua_State *lua, int table, int first = 1) {
    table = lua_absindex(lua, table);
    return {number(lua, table, first), number(lua, table, first + 1), number(lua, table, first + 2)};
}

Vec axisField(lua_State *lua, int table, const char *x, const char *y, const char *z) {
    return {field(lua, table, x), field(lua, table, y), field(lua, table, z)};
}

Quat rotation(lua_State *lua, int table) {
    table = lua_absindex(lua, table);
    const auto v = vector(lua, table, 4);
    return {v.x, v.y, v.z, number(lua, table, 7)};
}

void setVector(lua_State *lua, int table, int first, Vec v) {
    table = lua_absindex(lua, table);
    setNumber(lua, table, first, v.x);
    setNumber(lua, table, first + 1, v.y);
    setNumber(lua, table, first + 2, v.z);
}

void writeRotation(lua_State *lua, int table, Quat q) {
    table = lua_absindex(lua, table);
    setVector(lua, table, 4, {q.x, q.y, q.z});
    setNumber(lua, table, 7, q.w);
}

Quat cachedRotation(lua_State *lua, int table, const std::array<const char *, 4> &keys) {
    return {field(lua, table, keys[0]), field(lua, table, keys[1]),
            field(lua, table, keys[2]), field(lua, table, keys[3])};
}

void saveRotation(lua_State *lua, int table, const std::array<const char *, 4> &keys, Quat q) {
    const std::array<double, 4> values{q.x, q.y, q.z, q.w};
    for (std::size_t n = 0; n < keys.size(); ++n) {
        lua_pushnumber(lua, values[n]);
        lua_setfield(lua, table, keys[n]);
    }
}

void setFlag(lua_State *lua, int table, const char *key, bool value) {
    lua_pushboolean(lua, value);
    lua_setfield(lua, table, key);
}

Vec direction(Vec value, Vec fallback) {
    const double squared = value.squared();
    return squared < 1.e-14 ? fallback : value * (1 / std::sqrt(squared));
}

Quat swing(Vec from, Vec to) {
    // Keep the addition order of the reference at the antiparallel boundary.
    const double w = 1 + from.x * to.x + from.y * to.y + from.z * to.z;
    auto axis = from.cross(to);
    if (w < 1.e-7) {
        axis = direction(std::abs(from.x) < .8 ? Vec{0, from.z, -from.y} : Vec{-from.z, 0, from.x}, {0, 0, 1});
        return {axis.x, axis.y, axis.z, 0};
    }
    const auto scale = 1 / std::sqrt(axis.squared() + w * w);
    axis = axis * scale;
    return {axis.x, axis.y, axis.z, w * scale};
}

struct Axes {
    Vec tangent;
    std::optional<Vec> width;
};

Axes stripAxes(const std::array<Vec, 4> &points, Vec fallback) {
    const auto delta = points[1] - points[0];
    const auto length = std::sqrt(delta.squared());
    const auto tangent = length > 1.e-7 ? delta * (1 / length) : fallback;
    const auto width = (points[2] - points[0]) + (points[3] - points[1]);
    const auto perpendicular = width - tangent * width.dot(tangent);
    const auto span = std::sqrt(perpendicular.squared());
    return {tangent, span > 1.e-7 ? std::optional{perpendicular * (1 / span)} : std::nullopt};
}

Vec originalPoint(lua_State *lua, int row, int point) {
    const int top = lua_gettop(lua);
    lua_rawgeti(lua, row, point);
    lua_getfield(lua, -1, "samplePose");
    if (!lua_toboolean(lua, -1))
        lua_rawgeti(lua, 2, index(lua, row, point + 4));
    const auto result = vector(lua, -1);
    lua_settop(lua, top);
    return result;
}

Axes originalAxes(lua_State *lua, int row, Vec source, Vec next) {
    if (flag(lua, row, "tx")) {
        const auto tangent = axisField(lua, row, "tx", "ty", "tz");
        const auto width = flag(lua, row, "wx") ?
            std::optional{axisField(lua, row, "wx", "wy", "wz")} : std::nullopt;
        return {tangent, width};
    }
    return stripAxes({source, next, originalPoint(lua, row, 3), originalPoint(lua, row, 4)}, {0, 1, 0});
}

Quat publishSwing(lua_State *lua, int row, lua_Integer node, Vec a, Vec b, Vec next) {
    const int top = lua_gettop(lua);
    lua_getfield(lua, row, "states");
    const int states = lua_gettop(lua);
    const bool contact = !flag(lua, 1, "refits");
    const bool garment = contact && flag(lua, states, "garmentFrames");
    if (contact)
        lua_getfield(lua, states, garment ? "garmentFrames" : "branch");
    const int frames = contact && lua_toboolean(lua, -1) ? lua_gettop(lua) : 2;
    lua_rawgeti(lua, frames, node);
    const auto src = rotation(lua, -1);
    const bool tip = flag(lua, row, "tip");
    if (tip && !flag(lua, row, "swingRoot") && !garment) {
        lua_settop(lua, top);
        return src;
    }
    Vec axis;
    if (contact) {
        // The child's edge is the incoming edge for a guided chain tip.
        lua_rawgeti(lua, row, tip ? 1 : 2);
        lua_getfield(lua, -1, "animation");
        axis = axisField(lua, lua_toboolean(lua, -1) ? lua_gettop(lua) : lua_gettop(lua) - 1,
                         "ux", "uy", "uz");
        if (tip)
            std::swap(a, b);
    } else {
        axis = direction(next - vector(lua, -1), {0, 0, 1});
    }
    lua_settop(lua, top);
    return swing(axis, direction(b - a, axis)) * src;
}

bool sameRow(lua_State *lua, int prior, const std::array<Vec, 4> &points) {
    for (std::size_t n = 0; n < points.size(); ++n) {
        if (!(vector(lua, prior, static_cast<int>(n) * 3 + 1) == points[n]))
            return false;
    }
    return true;
}

void refreshSamples(lua_State *lua) {
    const int top = lua_gettop(lua);
    lua_getfield(lua, 1, "stripSamples");
    const int samples = lua_gettop(lua);
    for (std::size_t n = 1; n <= lua_rawlen(lua, samples); ++n) {
        lua_rawgeti(lua, samples, static_cast<lua_Integer>(n));
        const int row = lua_gettop(lua);
        lua_getfield(lua, row, "a");
        const auto a = vector(lua, -1);
        lua_getfield(lua, row, "b");
        const auto b = vector(lua, -1);
        setVector(lua, row, 1, a + (b - a) * field(lua, row, "t"));
        lua_settop(lua, samples);
    }
    lua_settop(lua, top);
}

int stripFrames(lua_State *lua) {
    lua_settop(lua, 5);
    const bool selected = lua_toboolean(lua, 5);
    if (selected)
        lua_pushvalue(lua, 5);
    else
        lua_getfield(lua, 1, "stripRows");
    if (!lua_toboolean(lua, -1))
        return 0;
    const int rows = lua_gettop(lua);
    refreshSamples(lua);

    lua_getfield(lua, 1, "stripRotation");
    if (!lua_toboolean(lua, -1)) {
        lua_pop(lua, 1);
        lua_createtable(lua, 7, 0);
        setVector(lua, -1, 1, {});
        lua_pushvalue(lua, -1);
        lua_setfield(lua, 1, "stripRotation");
    }
    const int state = lua_gettop(lua);
    const bool publish = lua_toboolean(lua, 4);
    const bool capture = selected && !flag(lua, 1, "compact");
    const bool reuse = !selected && flag(lua, 1, "provisional");
    constexpr std::array<const char *, 4> poseKeys{"i", "j", "k", "w"};
    constexpr std::array<const char *, 4> deltaKeys{"x", "y", "z", "r"};
    bool reversible = false, rotationChanged = false;
    Quat delta;
    const auto count = lua_rawlen(lua, rows);
    for (std::size_t n = 1; n <= count; ++n) {
        lua_rawgeti(lua, rows, static_cast<lua_Integer>(n));
        const int row = lua_gettop(lua);
        const auto node = index(lua, row, 5);
        lua_rawgeti(lua, 2, node);
        const auto source = vector(lua, -1);
        const auto baseline = rotation(lua, -1);
        lua_rawgeti(lua, 2, index(lua, row, 6));
        const auto next = vector(lua, -1);
        std::array<Vec, 4> points{};
        for (std::size_t j = 0; j < points.size(); ++j) {
            lua_rawgeti(lua, row, static_cast<lua_Integer>(j + 1));
            points[j] = vector(lua, -1);
            lua_pop(lua, 1);
        }
        int prior = 0;
        if (reuse || capture) {
            lua_getfield(lua, row, "provisional");
            if (lua_toboolean(lua, -1))
                prior = lua_gettop(lua);
            else
                lua_pop(lua, 1);
        }
        if (capture && prior)
            setFlag(lua, prior, "valid", false);
        lua_rawgeti(lua, 3, node);
        const int output = lua_gettop(lua);
        if (publish)
            setVector(lua, output, 1, points[0]);

        if (reuse && prior && flag(lua, prior, "valid") && sameRow(lua, prior, points)) {
            writeRotation(lua, output, cachedRotation(lua, prior, poseKeys));
            delta = cachedRotation(lua, prior, deltaKeys);
            rotationChanged = true;
            reversible = flag(lua, prior, "reversible");
        } else if (reversible && !selected && flag(lua, row, "reverse") &&
                   (source - next).squared() > 1.e-14 && (points[0] - points[1]).squared() > 1.e-14) {
            writeRotation(lua, output, delta * baseline);
            reversible = false;
        } else {
            const auto original = originalAxes(lua, row, source, next);
            const auto solved = stripAxes(points, original.tangent);
            reversible = false;
            if (original.width && solved.width) {
                const auto turn = swing(original.tangent, solved.tangent);
                const auto width = turn.rotate(*original.width);
                const auto twist = solved.tangent.dot(width.cross(*solved.width));
                const auto cosine = width.dot(*solved.width);
                const auto half = .5 * std::atan2(twist, cosine);
                reversible = turn.w != 0 && (twist != 0 || cosine > 0);
                const auto xyz = solved.tangent * std::sin(half);
                delta = Quat{xyz.x, xyz.y, xyz.z, std::cos(half)} * turn;
                rotationChanged = true;
                const auto result = delta * baseline;
                writeRotation(lua, output, result);
                if (capture) {
                    int cache = prior;
                    if (!prior) {
                        lua_createtable(lua, 12, 10);
                        cache = lua_gettop(lua);
                        lua_pushvalue(lua, cache);
                        lua_setfield(lua, row, "provisional");
                    }
                    for (std::size_t j = 0; j < points.size(); ++j)
                        setVector(lua, cache, static_cast<int>(j) * 3 + 1, points[j]);
                    saveRotation(lua, cache, poseKeys, result);
                    saveRotation(lua, cache, deltaKeys, delta);
                    setFlag(lua, cache, "valid", true);
                    setFlag(lua, cache, "reversible", reversible);
                }
            } else if (publish) {
                writeRotation(lua, output, publishSwing(lua, row, node, points[0], points[1], next));
            }
        }
        lua_settop(lua, state);
    }
    if (rotationChanged)
        writeRotation(lua, state, delta);
    if (capture)
        setFlag(lua, 1, "provisional", true);
    lua_pushboolean(lua, true);
    return 1;
}

Vec arguments(lua_State *lua, int first) {
    return {lua_tonumber(lua, first), lua_tonumber(lua, first + 1), lua_tonumber(lua, first + 2)};
}

int push(lua_State *lua, Vec value) {
    lua_pushnumber(lua, value.x);
    lua_pushnumber(lua, value.y);
    lua_pushnumber(lua, value.z);
    return 3;
}

Vec limitCone(Vec axis, Vec candidate, double dot, double cosine, double sine) {
    const auto tangent = candidate - axis * std::clamp(dot, -1., 1.);
    const auto squared = tangent.squared();
    if (squared < 1.e-14)
        return axis;
    return axis * cosine + tangent * (1 / std::sqrt(squared)) * sine;
}

int fitCone(lua_State *lua) {
    const auto point = arguments(lua, 1);
    const auto parent = arguments(lua, 4);
    const auto axis = arguments(lua, 7);
    const auto length = lua_tonumber(lua, 10);
    const auto cosine = number(lua, 11, 4);
    auto candidate = direction(point - parent, axis);
    const auto dot = axis.dot(candidate);
    if (cosine > -1 && (dot < cosine || cosine > 1))
        candidate = limitCone(axis, candidate, dot, cosine, number(lua, 11, 5));
    return push(lua, parent + candidate * length);
}

int coneDirection(lua_State *lua) {
    const auto axis = arguments(lua, 1);
    const auto cosine = number(lua, 8, 4);
    const auto sine = number(lua, 8, 5);
    if (cosine == 1 && sine == 0)
        return push(lua, axis);
    return push(lua, limitCone(axis, arguments(lua, 4), lua_tonumber(lua, 7), cosine, sine));
}

} // namespace

void installStripFrameKernels(lua_State *lua) {
    const luaL_Reg kernels[] = {
        {"stripFrames", stripFrames}, {"fitCone", fitCone}, {"coneDirection", coneDirection}, {nullptr, nullptr}
    };
    luaL_newlib(lua, kernels);
    lua_setglobal(lua, "IASPalStripFrameKernels");
}

} // namespace ias::game
