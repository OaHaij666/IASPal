#include "contact_kernels.hpp"
#include "tail_kernels.hpp"

#include "../solver.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <new>
#include <optional>
#include <utility>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {
constexpr double minimumSquared = 1.e-24;
constexpr double contactSlop = 1.e-7;

struct Body {
    Vec start, axis;
    double radius, kind, axisSquared;
};

struct Contact {
    double clothPosition = 0, bodyPosition = 0;
    Vec normal;
    double gap = 0;
};

double clamp(double x, double lo, double hi) {
    return std::max(lo, std::min(hi, x));
}

double numericField(lua_State *lua, int row, int field) {
    lua_rawgeti(lua, row, field);
    const auto value = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

Vec vectorField(lua_State *lua, int row, int first = 1) {
    return {numericField(lua, row, first), numericField(lua, row, first + 1), numericField(lua, row, first + 2)};
}

double numberField(lua_State *lua, int row, const char *key) {
    lua_getfield(lua, row, key);
    const auto value = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

bool flagField(lua_State *lua, int row, const char *key) {
    lua_getfield(lua, row, key);
    const bool value = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return value;
}

int tableField(lua_State *lua, int row, const char *key) {
    lua_getfield(lua, row, key);
    return lua_gettop(lua);
}

int indexedTable(lua_State *lua, int row, lua_Integer index) {
    lua_rawgeti(lua, row, index);
    return lua_gettop(lua);
}

void copyField(lua_State *lua, int dst, const char *key, int src, const char *field) {
    lua_getfield(lua, src, field);
    lua_setfield(lua, dst, key);
}

void clearField(lua_State *lua, int row, const char *key) {
    lua_pushnil(lua);
    lua_setfield(lua, row, key);
}

void setFlag(lua_State *lua, int row, const char *key, bool value) {
    lua_pushboolean(lua, value);
    lua_setfield(lua, row, key);
}

void setFields(lua_State *lua, int row, const char *x, const char *y, const char *z, Vec value) {
    lua_pushnumber(lua, value.x);
    lua_setfield(lua, row, x);
    lua_pushnumber(lua, value.y);
    lua_setfield(lua, row, y);
    lua_pushnumber(lua, value.z);
    lua_setfield(lua, row, z);
}

Vec namedVector(lua_State *lua, int row, const char *x, const char *y, const char *z) {
    return {numberField(lua, row, x), numberField(lua, row, y), numberField(lua, row, z)};
}

std::optional<double> optionalNumber(lua_State *lua, int row, const char *name) {
    lua_getfield(lua, row, name);
    const bool present = lua_toboolean(lua, -1);
    const auto value = present ? luaL_checknumber(lua, -1) : 0;
    lua_pop(lua, 1);
    return present ? std::optional<double>(value) : std::nullopt;
}

bool sameField(lua_State *lua, int first, const char *a, int second, const char *b) {
    lua_getfield(lua, first, a);
    lua_getfield(lua, second, b);
    const bool equal = lua_rawequal(lua, -1, -2);
    lua_pop(lua, 2);
    return equal;
}

void setVector(lua_State *lua, int row, Vec value) {
    int axis = 1;
    for (double component : {value.x, value.y, value.z}) {
        lua_pushnumber(lua, component);
        lua_rawseti(lua, row, axis++);
    }
}

void setNumber(lua_State *lua, int row, const char *key, double value) {
    lua_pushnumber(lua, value);
    lua_setfield(lua, row, key);
}

void setNumber(lua_State *lua, int row, int key, double value) {
    lua_pushnumber(lua, value);
    lua_rawseti(lua, row, key);
}

int ensureTable(lua_State *lua, int row, const char *key, int length) {
    lua_getfield(lua, row, key);
    if (lua_isnil(lua, -1)) {
        lua_pop(lua, 1);
        lua_createtable(lua, length, 0);
        lua_pushvalue(lua, -1);
        lua_setfield(lua, row, key);
    }
    return lua_gettop(lua);
}

Body bodyField(lua_State *lua, int row, bool readCache = true, bool readSphereAxis = false) {
    const auto kind = numericField(lua, row, 9);
    const auto axis = kind != 0 || readSphereAxis ? vectorField(lua, row, 4) : Vec{};
    auto axisSquared = kind == 0 ? 0. : axis.squared();
    if (readCache) {
        lua_pushliteral(lua, "axis2");
        lua_rawget(lua, row);
        if (lua_toboolean(lua, -1))
            axisSquared = luaL_checknumber(lua, -1);
        lua_pop(lua, 1);
    }
    return {vectorField(lua, row), axis, numericField(lua, row, 8), kind, axisSquared};
}

// Minimize distance minus the linearly varying radius where the closest
// capsule feature stays fixed (start cap, cylinder, or end cap).
double bestParameter(Vec point, Vec direction, double taper, double lo, double hi) {
    const auto speed = direction.squared();
    if (speed <= minimumSquared)
        return taper > 0 ? hi : lo;
    const auto center = -point.dot(direction) / speed;
    if (taper == 0)
        return clamp(center, lo, hi);
    if (taper * taper >= speed)
        return taper > 0 ? hi : lo;
    const auto shift = taper * std::sqrt((point + direction * center).squared() /
                                        (speed * (speed - taper * taper)));
    return clamp(center + shift, lo, hi);
}

Vec degenerateNormal(Vec cloth, Vec body) {
    auto normal = cloth.cross(body);
    const auto clothSquared = cloth.squared(), bodySquared = body.squared();
    auto normalSquared = normal.squared();
    if (normalSquared <= 1.e-14 * clothSquared * bodySquared) {
        if (std::max(clothSquared, bodySquared) <= minimumSquared)
            return {1, 0, 0};
        const auto [x, y, z] = bodySquared > clothSquared ? body : cloth;
        if (std::abs(x) <= std::min(std::abs(y), std::abs(z)))
            normal = {0, z, -y};
        else if (std::abs(y) <= std::abs(z))
            normal = {-z, 0, x};
        else
            normal = {y, -x, 0};
        normalSquared = normal.squared();
    }
    return normal * (1 / std::sqrt(normalSquared));
}

Contact contactWithUniformRadius(Vec offset, Vec cloth, Vec body, double radius, double bodyRadius,
                                 double t, double v) {
    const auto distance = std::sqrt(offset.squared());
    const auto normal = distance > 1.e-12 ? Vec{offset.x / distance, offset.y / distance, offset.z / distance} :
                                            degenerateNormal(cloth, body);
    return {t, v, normal, distance - radius - bodyRadius};
}

Contact closestUniformSegment(Vec p, Vec d, Vec u, double u2, double radius, double bodyRadius) {
    const auto d2 = d.squared(), du = d.dot(u), dp = d.dot(p), up = u.dot(p);
    double t = 0, v = 0;
    double capProjection = 0;
    bool cap = false;
    if (u2 <= minimumSquared || (up < 0 && up + du < 0 && d2 > minimumSquared)) {
        cap = true;
        capProjection = -dp;
    } else if (up > u2 && up + du > u2 && d2 > minimumSquared) {
        v = 1;
        cap = true;
        capProjection = du - dp;
    } else {
        const auto projected = du * up - u2 * dp;
        if (projected > 0) {
            const auto determinant = d2 * u2 - du * du;
            if (determinant > 1.e-14 * d2 * u2)
                t = projected < determinant ? projected / determinant : 1;
        }
        const auto along = up + du * t;
        if (along < 0) {
            cap = true;
            capProjection = -dp;
        } else if (along > u2) {
            v = 1;
            cap = true;
            capProjection = du - dp;
        } else {
            v = along / u2;
        }
    }
    if (cap && d2 > minimumSquared)
        t = capProjection <= 0 ? 0 : capProjection < d2 ? capProjection / d2 : 1;
    return contactWithUniformRadius(p + d * t - u * v, d, u, radius, bodyRadius, t, v);
}

Contact closestPoint(Vec p, Vec u, double u2, double radius, double bodyRadius) {
    double v = 0;
    if (u2 > minimumSquared) {
        const auto along = u.dot(p);
        if (along > 0) {
            v = along < u2 ? along / u2 : 1;
            p = p - u * v;
        }
    }
    return contactWithUniformRadius(p, {}, u, radius, bodyRadius, 0, v);
}

Contact closest(Vec a, Vec b, const Body &body, double ra, double rb, bool point) {
    auto p = a - body.start;
    if (body.kind == 0 && ra == rb) {
        Vec d{};
        double t = 0;
        if (!point) {
            d = b - a;
            const auto projection = -d.dot(p);
            if (projection > 0) {
                const auto d2 = d.squared();
                if (d2 > minimumSquared) {
                    t = projection < d2 ? projection / d2 : 1;
                    p = p + d * t;
                }
            }
        }
        return contactWithUniformRadius(p, d, {}, ra, body.radius, t, 0);
    }
    const auto u = body.kind == 0 ? Vec{} : body.axis;
    const auto u2 = body.axisSquared;
    if (point && ra == rb)
        return closestPoint(p, u, u2, ra, body.radius);
    const auto d = b - a;
    if (ra == rb)
        return closestUniformSegment(p, d, u, u2, ra, body.radius);

    double v0 = 0, vd = 0, cut1 = 1, cut2 = 1;
    if (u2 > minimumSquared) {
        v0 = p.dot(u) / u2;
        vd = d.dot(u) / u2;
        const auto v1 = v0 + vd;
        if ((v0 < 0 && v1 > 0) || (v1 < 0 && v0 > 0) || (v0 < 1 && v1 > 1) || (v1 < 1 && v0 > 1)) {
            cut1 = clamp(-v0 / vd, 0, 1);
            cut2 = clamp((1 - v0) / vd, 0, 1);
            if (cut1 > cut2)
                std::swap(cut1, cut2);
        }
    }
    Contact result;
    result.gap = std::numeric_limits<double>::infinity();
    double distance = 0;
    const auto taper = rb - ra;
    double lo = 0;
    for (const auto hi : {cut1, cut2, 1.}) {
        if (hi > lo) {
            const auto middle = v0 + vd * (lo + hi) * .5;
            const auto offset = middle >= 1 ? 1 : middle > 0 ? v0 : 0;
            const auto slope = middle > 0 && middle < 1 ? vd : 0;
            const auto s = bestParameter(p - u * offset, d - u * slope, taper, lo, hi);
            const auto v = clamp(v0 + vd * s, 0, 1);
            const auto normal = p + d * s - u * v;
            const auto length = std::sqrt(normal.squared());
            const auto gap = length - (ra + taper * s) - body.radius;
            if (gap < result.gap) {
                result = {s, v, normal, gap};
                distance = length;
            }
        }
        if (hi == 1)
            break;
        lo = hi;
    }
    result.normal = distance > 1.e-12 ? result.normal * (1 / distance) : degenerateNormal(d, u);
    return result;
}

double support(Vec a, Vec b, const Body &body, double ra, double rb, Vec normal, bool edge) {
    auto start = (a - body.start).dot(normal) - ra;
    if (edge) {
        const auto tail = (b - body.start).dot(normal) - rb;
        if (tail < start)
            start = tail;
    }
    if (body.kind == 1) {
        const auto along = body.axis.dot(normal);
        if (along > 0)
            start -= along;
    }
    return start - body.radius;
}

std::optional<Contact> findLinear(Vec a, Vec b, Vec an, Vec bn, const Body &c, const Body &cn,
                                  double ra, double rb, bool startPoint, bool endPoint) {
    const auto da = an - a, db = bn - b;
    const auto dc = cn.start - c.start, du = cn.axis - c.axis;
    const auto dr = cn.radius - c.radius;
    const bool uniform = ra == rb, capsule = cn.kind == 1;
    const bool endEdge = !endPoint || !uniform;
    const auto radiusAt = [&](double t) { return c.radius + dr * t; };
    const auto interpolate = [&](double t) {
        const auto axis = c.axis + du * t;
        const Body body{c.start + dc * t, axis, radiusAt(t), c.kind, c.kind == 0 ? 0. : axis.squared()};
        return closest(a + da * t, b + db * t, body, ra, rb, startPoint && endPoint);
    };

    double time = 0;
    auto hit = closest(a, b, c, ra, rb, startPoint);
    if (hit.gap <= contactSlop) {
        const auto motionA = std::array{da.x, da.y, da.z};
        const auto motionB = std::array{db.x, db.y, db.z};
        const auto motionBody = std::array{dc.x, dc.y, dc.z};
        const auto motionAxis = std::array{du.x, du.y, du.z};
        const auto normal = std::array{hit.normal.x, hit.normal.y, hit.normal.z};
        double inward = dr;
        for (int i = 0; i < 3; ++i) {
            const auto clothDelta = (1 - hit.clothPosition) * motionA[i] + hit.clothPosition * motionB[i];
            const auto bodyDelta = motionBody[i] + (c.kind == 1 ? hit.bodyPosition * motionAxis[i] : 0);
            inward += (bodyDelta - clothDelta) * normal[i];
        }
        if (inward > 1.e-12)
            return hit;
        if (hit.gap < -contactSlop || support(an, bn, cn, ra, rb, hit.normal, endEdge) >= -contactSlop)
            return {};
        time = 1.e-6;
        hit = interpolate(time);
    }

    // Conservative advancement along the current separating normal. Each
    // iteration retains both terminal endpoints for the support test.
    for (int pass = 1; pass <= 32; ++pass) {
        const auto finish = support(an, bn, cn, ra, rb, hit.normal, endEdge);
        if (finish >= 0 && hit.gap >= 0)
            return {};
        if (hit.gap <= contactSlop || pass == 32)
            return hit;
        const auto next = time + (1 - time) * hit.gap / (hit.gap - finish);
        if (next <= time)
            return hit;
        time = next;
        const auto previousNormal = hit.normal;
        const auto radius = radiusAt(time);
        if (uniform) {
            const auto start = a + da * time;
            const auto origin = start - (c.start + dc * time);
            const auto axis = capsule ? c.axis + du * time : Vec{};
            const auto axisSquared = axis.squared();
            hit = startPoint && !endEdge ? closestPoint(origin, axis, axisSquared, ra, radius) :
                                           closestUniformSegment(origin, b + db * time - start, axis, axisSquared, ra, radius);
        } else {
            hit = interpolate(time);
        }
        if (ra + (rb - ra) * hit.clothPosition + radius <= contactSlop && std::abs(hit.gap) <= contactSlop) {
            hit.normal = previousNormal;
            return hit;
        }
    }
    return {};
}

int pushContact(lua_State *lua, const Contact &hit, bool withGap) {
    lua_pushnumber(lua, hit.clothPosition);
    lua_pushnumber(lua, hit.bodyPosition);
    lua_pushnumber(lua, hit.normal.x);
    lua_pushnumber(lua, hit.normal.y);
    lua_pushnumber(lua, hit.normal.z);
    if (withGap)
        lua_pushnumber(lua, hit.gap);
    return withGap ? 6 : 5;
}

int closestLua(lua_State *lua) {
    const bool point = lua_rawequal(lua, 1, 2);
    const auto a = vectorField(lua, 1);
    return pushContact(lua, closest(a, point ? a : vectorField(lua, 2), bodyField(lua, 3),
                                    luaL_checknumber(lua, 4), luaL_checknumber(lua, 5), point), true);
}

struct Arc {
    Vec start, finish, offset;
    Vec from, to;
    double fromW, toW;
    double error = 0, halfAngle = 0, sign = 1, inverseSine = 0;

    Vec point(double time) const {
        auto left = 1 - time;
        auto right = time * sign;
        if (halfAngle != 0) {
            left = std::sin(left * halfAngle) * inverseSine;
            right = std::sin(time * halfAngle) * inverseSine * sign;
        }
        const auto q = from * left + to * right;
        const auto w = left * fromW + right * toW;
        const auto cross = q.cross(offset) * 2;
        const auto position = start + (finish - start) * time + offset;
        return {position.x + w * cross.x + q.y * cross.z - q.z * cross.y,
                position.y + w * cross.y + q.z * cross.x - q.x * cross.z,
                position.z + w * cross.z + q.x * cross.y - q.y * cross.x};
    }
};

Arc readArc(lua_State *lua, int bone, int offset) {
    lua_rawgeti(lua, 3, bone);
    lua_pushvalue(lua, -1);
    lua_rawget(lua, 1);
    lua_insert(lua, -2);
    lua_rawget(lua, 2);
    const int source = lua_gettop(lua) - 1, target = source + 1;
    Arc arc{vectorField(lua, source), vectorField(lua, target), vectorField(lua, 3, offset),
            vectorField(lua, source, 4), vectorField(lua, target, 4), numericField(lua, source, 7),
            numericField(lua, target, 7)};
    lua_pop(lua, 2);
    const auto [x, y, z] = arc.from;
    const auto [a, b, c] = arc.to;
    const double w = arc.fromW, r = arc.toW;
    if ((arc.offset.x == 0 && arc.offset.y == 0 && arc.offset.z == 0) ||
        (x == a && y == b && z == c && w == r))
        return arc;
    const auto dot = arc.from.dot(arc.to) + w * r;
    arc.sign = dot < 0 ? -1 : 1;
    const auto half = std::acos(std::min(1., std::abs(dot)));
    if (half < 1.e-8)
        return arc;
    const Vec axis{w * a - x * r - y * c + z * b,
                   w * b + x * c - y * r - z * a,
                   w * c - x * b + y * a - z * r};
    const auto squared = axis.squared();
    if (squared <= minimumSquared)
        return arc;
    const auto lever = std::sqrt(arc.offset.cross(axis).squared() / squared);
    arc.error = .5 * lever * half * half;
    arc.halfAngle = half;
    return arc;
}

using Bounds = std::array<double, 6>;

Bounds readBounds(lua_State *lua, int row) {
    return {numericField(lua, row, 1), numericField(lua, row, 2), numericField(lua, row, 3),
            numericField(lua, row, 4), numericField(lua, row, 5), numericField(lua, row, 6)};
}

void writeBounds(lua_State *lua, int row, const Bounds &bounds) {
    for (int i = 0; i < 6; ++i)
        setNumber(lua, row, i + 1, bounds[i]);
}

Bounds bodyBounds(Vec start, Vec delta, double radius, bool exactStart) {
    if (exactStart) {
        return {delta.x < 0 ? start.x + delta.x - radius : start.x - radius,
                delta.y < 0 ? start.y + delta.y - radius : start.y - radius,
                delta.z < 0 ? start.z + delta.z - radius : start.z - radius,
                delta.x < 0 ? start.x + radius : start.x + delta.x + radius,
                delta.y < 0 ? start.y + radius : start.y + delta.y + radius,
                delta.z < 0 ? start.z + radius : start.z + delta.z + radius};
    }
    const auto tail = start + delta;
    return {std::min(start.x, tail.x) - radius, std::min(start.y, tail.y) - radius,
            std::min(start.z, tail.z) - radius, std::max(start.x, tail.x) + radius,
            std::max(start.y, tail.y) + radius, std::max(start.z, tail.z) + radius};
}

int prepareColliderLua(lua_State *lua) {
    constexpr int old = 4, col = 5;
    const auto kind = numericField(lua, col, 9);
    if (kind == 2) {
        lua_pushnil(lua);
        lua_setfield(lua, col, "bounds");
        lua_pushnil(lua);
        lua_setfield(lua, col, "arcSamples");
        setNumber(lua, col, "sweepPadding", 0);
        return 0;
    }
    lua_pushboolean(lua, false);
    lua_setfield(lua, col, "chordsReady");
    const auto start = vectorField(lua, col);
    const auto radius = numericField(lua, col, 8);
    const auto axis = kind == 0 ? Vec{} : vectorField(lua, col, 4);
    setNumber(lua, col, "axis2", axis.squared());
    const auto box = bodyBounds(start, kind == 1 ? axis : Vec{}, radius + contactSlop, true);
    writeBounds(lua, ensureTable(lua, col, "box", 6), box);
    setNumber(lua, col, "supportRoundoff", 1.e-12 *
              (std::max(-box[0], box[3]) + std::max(-box[1], box[4]) + std::max(-box[2], box[5])));
    auto bounds = box;
    int steps = 1;
    double pad = 0;
    if (lua_toboolean(lua, 1)) {
        auto a = readArc(lua, 1, 3);
        auto b = kind == 1 ? readArc(lua, 2, 6) : Arc{};
        const auto error = std::max(a.error, b.error);
        const auto tolerance = clamp(radius * .02, 1.e-5, .0005);
        if (error > tolerance)
            steps = static_cast<int>(std::min(std::ceil(std::sqrt(error / tolerance)), 32.));
        pad = error / (steps * steps);
        const auto oldRadius = numericField(lua, old, 8);
        const auto oldBox = tableField(lua, old, "box");
        Bounds previous;
        if (lua_isnil(lua, oldBox)) {
            const auto oldAxis = numericField(lua, old, 9) == 1 ? vectorField(lua, old, 4) : Vec{};
            previous = bodyBounds(vectorField(lua, old), oldAxis, oldRadius + contactSlop, false);
            writeBounds(lua, ensureTable(lua, old, "box", 6), previous);
        } else {
            previous = readBounds(lua, oldBox);
        }
        for (int i = 0; i < 3; ++i) {
            bounds[i] = std::min(previous[i], box[i]) - pad;
            bounds[i + 3] = std::max(previous[i + 3], box[i + 3]) + pad;
        }
        if (steps > 1) {
            if (a.halfAngle != 0)
                a.inverseSine = 1 / std::sin(a.halfAngle);
            if (b.halfAngle != 0)
                b.inverseSine = 1 / std::sin(b.halfAngle);
            const auto cache = ensureTable(lua, col, "arcCache", steps - 1);
            lua_pushvalue(lua, cache);
            lua_setfield(lua, col, "arcSamples");
            for (int i = 1; i < steps; ++i) {
                lua_rawgeti(lua, cache, i);
                if (lua_isnil(lua, -1)) {
                    lua_pop(lua, 1);
                    lua_createtable(lua, 9, 0);
                    lua_pushvalue(lua, -1);
                    lua_rawseti(lua, cache, i);
                }
                const auto sample = lua_gettop(lua);
                const auto t = static_cast<double>(i) / steps;
                const auto point = a.point(t);
                const auto delta = kind == 1 ? b.point(t) - point : Vec{};
                const auto r = oldRadius + (radius - oldRadius) * t;
                setVector(lua, sample, point);
                setNumber(lua, sample, 4, delta.x);
                setNumber(lua, sample, 5, delta.y);
                setNumber(lua, sample, 6, delta.z);
                setNumber(lua, sample, 8, r);
                setNumber(lua, sample, 9, kind);
                lua_pop(lua, 1);
                const auto sampleBounds = bodyBounds(point, delta, r + pad + contactSlop, false);
                for (int j = 0; j < 3; ++j) {
                    bounds[j] = std::min(bounds[j], sampleBounds[j]);
                    bounds[j + 3] = std::max(bounds[j + 3], sampleBounds[j + 3]);
                }
            }
            for (auto i = lua_rawlen(lua, cache); i >= static_cast<std::size_t>(steps); --i) {
                lua_pushnil(lua);
                lua_rawseti(lua, cache, i);
            }
        }
    }
    if (steps == 1) {
        lua_pushnil(lua);
        lua_setfield(lua, col, "arcSamples");
    }
    setNumber(lua, col, "sweepPadding", pad);
    writeBounds(lua, ensureTable(lua, col, "bounds", 6), bounds);
    return 1;
}

Bounds chordBounds(const Body &a, const Body &b) {
    const auto first = bodyBounds(a.start, a.kind == 1 ? a.axis : Vec{}, a.radius, false);
    const auto second = bodyBounds(b.start, b.kind == 1 ? b.axis : Vec{}, b.radius, false);
    Bounds result;
    for (int i = 0; i < 3; ++i) {
        result[i] = std::min(first[i], second[i]) - contactSlop;
        result[i + 3] = std::max(first[i + 3], second[i + 3]) + contactSlop;
    }
    return result;
}

bool withinSweep(Vec a, Vec b, Vec an, Vec bn, const Bounds &bounds, double ra, double rb) {
    const std::array<double, 3> startA{a.x, a.y, a.z}, startB{b.x, b.y, b.z},
                                endA{an.x, an.y, an.z}, endB{bn.x, bn.y, bn.z};
    for (int i = 0; i < 3; ++i) {
        const auto lo = bounds[i], hi = bounds[i + 3];
        if ((startA[i] + ra < lo && startB[i] + rb < lo && endA[i] + ra < lo && endB[i] + rb < lo) ||
            (startA[i] - ra > hi && startB[i] - rb > hi && endA[i] - ra > hi && endB[i] - rb > hi))
            return false;
    }
    return true;
}

struct SweepCache {
    Body start;
    std::array<Body, 32> bodies;
    std::array<Bounds, 32> bounds;
};

const SweepCache &sweepCache(lua_State *lua, int old, int col, int samples, std::size_t steps) {
    lua_getfield(lua, col, "nativeChords");
    auto *cache = static_cast<SweepCache *>(lua_touserdata(lua, -1));
    const bool created = !cache;
    if (created) {
        lua_pop(lua, 1);
        cache = new (lua_newuserdatauv(lua, sizeof(SweepCache), 0)) SweepCache{};
        lua_pushvalue(lua, -1);
        lua_setfield(lua, col, "nativeChords");
    }
    lua_pop(lua, 1);
    if (created || !flagField(lua, col, "chordsReady")) {
        cache->start = bodyField(lua, old, true, true);
        const auto end = bodyField(lua, col, false, true);
        auto prior = cache->start;
        for (std::size_t i = 0; i < steps; ++i) {
            auto next = end;
            if (i + 1 < steps) {
                lua_rawgeti(lua, samples, i + 1);
                next = bodyField(lua, lua_gettop(lua), true, true);
                lua_pop(lua, 1);
            }
            cache->bodies[i] = next;
            cache->bounds[i] = chordBounds(prior, next);
            prior = next;
        }
        lua_pushboolean(lua, true);
        lua_setfield(lua, col, "chordsReady");
    }
    return *cache;
}

std::optional<Contact> findSweep(lua_State *lua, Vec a, Vec b, Vec an, Vec bn, int old, int col,
                                 double ra, double rb, bool startPoint, bool endPoint, bool terminalNear) {
    const auto samples = tableField(lua, col, "arcSamples");
    const auto bounds = tableField(lua, col, "bounds");
    const bool hasBounds = lua_toboolean(lua, bounds);
    if (hasBounds && !terminalNear &&
        !withinSweep(a, b, an, bn, readBounds(lua, bounds), ra, rb))
        return {};
    const auto point = startPoint && endPoint && ra == rb;
    if (hasBounds) {
        lua_getfield(lua, col, "sweepPadding");
        const auto pad = lua_tonumber(lua, -1);
        lua_pop(lua, 1);
        ra += pad;
        rb += pad;
    }
    if (!hasBounds || !lua_toboolean(lua, samples)) {
        const auto start = bodyField(lua, old, true, true), end = bodyField(lua, col, false, true);
        if (!hasBounds && !withinSweep(a, b, an, bn, chordBounds(start, end), ra, rb))
            return {};
        return findLinear(a, b, an, bn, start, end, ra, rb, startPoint, endPoint);
    }
    // Keep the subdivided body geometry and cloth coordinates in C++ for
    // the whole sweep. Neighbouring probes share the exact authored samples.
    const auto steps = lua_rawlen(lua, samples) + 1;
    if (steps > 32)
        luaL_error(lua, "invalid collider sweep subdivision");
    const auto &cache = sweepCache(lua, old, col, samples, steps);
    auto a0 = a, b0 = b;
    auto c0 = cache.start;
    auto point0 = startPoint;
    const auto da = an - a, db = bn - b;
    for (std::size_t i = 1; i <= steps; ++i) {
        auto a1 = an, b1 = bn;
        const auto &c1 = cache.bodies[i - 1];
        bool point1 = endPoint;
        if (i < steps) {
            const auto time = static_cast<double>(i) / steps;
            a1 = a + da * time;
            b1 = point ? a1 : b + db * time;
            point1 = point;
        }
        if (withinSweep(a0, b0, a1, b1, cache.bounds[i - 1], ra, rb)) {
            const auto hit = findLinear(a0, b0, a1, b1, c0, c1, ra, rb, point0, point1);
            if (hit)
                return hit;
        }
        a0 = a1;
        b0 = b1;
        c0 = c1;
        point0 = point1;
    }
    return {};
}

int findSweepLua(lua_State *lua) {
    const bool startPoint = lua_rawequal(lua, 1, 2), endPoint = lua_rawequal(lua, 3, 4);
    const auto a = vectorField(lua, 1), an = vectorField(lua, 3);
    const auto b = startPoint ? a : vectorField(lua, 2), bn = endPoint ? an : vectorField(lua, 4);
    const auto hit = findSweep(lua, a, b, an, bn, 5, 6, luaL_checknumber(lua, 7), luaL_checknumber(lua, 8),
                               startPoint, endPoint, lua_toboolean(lua, 9));
    return hit ? pushContact(lua, *hit, false) : 0;
}

int separatingSide(Vec a, Vec b, const Bounds &box, double ra, double rb) {
    const std::array<double, 3> first{a.x, a.y, a.z}, second{b.x, b.y, b.z};
    for (int i = 0; i < 3; ++i) {
        if (first[i] + ra < box[i] && second[i] + rb < box[i])
            return -i - 1;
        if (first[i] - ra > box[i + 3] && second[i] - rb > box[i + 3])
            return i + 1;
    }
    return 0;
}

int separatingSide(lua_State *lua, int col, Vec a, Vec b, double ra, double rb) {
    const auto box = readBounds(lua, tableField(lua, col, "box"));
    lua_pop(lua, 1);
    return separatingSide(a, b, box, ra, rb);
}

double supportPlane(lua_State *lua, int col, const Body &body, Vec normal) {
    auto offset = body.start.dot(normal);
    if (body.kind == 1)
        offset += std::max(0., body.axis.dot(normal));
    return offset + body.radius + numberField(lua, col, "worldRoundoff") + contactSlop;
}

bool abovePlane(Vec a, Vec b, double ra, double rb, Vec normal, double plane) {
    return a.dot(normal) > plane + ra && b.dot(normal) > plane + rb;
}

void storeContact(lua_State *lua, int witness, const Contact &contact) {
    setNumber(lua, witness, "s", contact.clothPosition);
    setNumber(lua, witness, "u", contact.bodyPosition);
    setFields(lua, witness, "x", "y", "z", contact.normal);
}

struct Impact { std::optional<Contact> hit; bool clear = false, queried = false; };

Impact sweptImpact(lua_State *lua, int a0, int b0, int a1, int b1, int old, int col,
                    double ra, double rb, int witness = 0, int tip = 0) {
    const auto top = lua_gettop(lua);
    const bool startPoint = lua_rawequal(lua, a0, b0), endPoint = lua_rawequal(lua, a1, b1);
    const auto an = vectorField(lua, a1), bn = endPoint ? an : vectorField(lua, b1);
    const auto a = vectorField(lua, a0), b = startPoint ? a : vectorField(lua, b0);
    const auto body = bodyField(lua, col);
    const auto pad = numberField(lua, col, "contactPad");
    const bool edge = !startPoint || ra != rb;

    // Reuse a separating normal from the preceding iteration when it covers
    // both end poses and the complete rotation padding.
    if (witness && flagField(lua, witness, "sepX")) {
        const auto normal = namedVector(lua, witness, "sepX", "sepY", "sepZ");
        const auto plane = supportPlane(lua, col, body, normal);
        setNumber(lua, witness, "plane", plane);
        if (abovePlane(an, bn, ra, rb, normal, plane + pad) &&
            support(a, b, bodyField(lua, old, false), ra, rb, normal, edge) > pad)
            return {{}, true};
    }
    const auto side = separatingSide(lua, col, an, bn, ra, rb);
    Contact terminal;
    if (side == 0) {
        terminal = closest(an, bn, body, ra, rb, endPoint);
        if (tip) {
            copyField(lua, tip, "tipRevision", b1, "revision");
            setNumber(lua, tip, "tipGap", terminal.gap);
            setFields(lua, tip, "tipNX", "tipNY", "tipNZ", terminal.normal);
        }
        if (witness) {
            setNumber(lua, witness, "gap", terminal.gap);
            if (terminal.gap > pad) {
                setFields(lua, witness, "sepX", "sepY", "sepZ", terminal.normal);
                setNumber(lua, witness, "plane", supportPlane(lua, col, body, terminal.normal));
            } else {
                clearField(lua, witness, "plane");
                clearField(lua, witness, "sepX");
            }
            if (terminal.gap < 0)
                storeContact(lua, witness, terminal);
        }
        const auto oldBody = bodyField(lua, old, false);
        const bool endEdge = !endPoint || ra != rb;
        if (terminal.gap > pad) {
            if (support(a, b, oldBody, ra, rb, terminal.normal, edge) > pad &&
                support(an, bn, body, ra, rb, terminal.normal, endEdge) > pad)
                return {{}, true};
        } else if (terminal.gap <= 0) {
            const auto ha = .5 * ra, hb = .5 * rb;
            if (support(a, b, oldBody, ha, hb, terminal.normal, edge) + .5 * oldBody.radius > pad &&
                support(an, bn, body, ha, hb, terminal.normal, endEdge) + .5 * body.radius > pad)
                return {};
        }
    } else {
        const auto bounds = readBounds(lua, tableField(lua, col, "bounds"));
        lua_pop(lua, 1);
        const auto i = std::abs(side) - 1;
        const std::array<double, 3> startA{a.x, a.y, a.z}, endA{an.x, an.y, an.z},
                                    startB{b.x, b.y, b.z}, endB{bn.x, bn.y, bn.z};
        if (side < 0) {
            const auto lo = bounds[i];
            if (endA[i] + ra < lo && startA[i] + ra < lo && endB[i] + rb < lo && startB[i] + rb < lo)
                return {{}, true};
        } else {
            const auto hi = bounds[i + 3];
            if (endA[i] - ra > hi && startA[i] - ra > hi && endB[i] - rb > hi && startB[i] - rb > hi)
                return {{}, true};
        }
    }
    auto hit = findSweep(lua, a, b, an, bn, old, col, ra, rb, startPoint, endPoint, side == 0);
    lua_settop(lua, top);
    if (hit && side == 0 && terminal.gap <= 0 && terminal.normal.dot(hit->normal) > .5)
        return {};
    return {hit, false, true};
}

int sweptImpactLua(lua_State *lua) {
    const auto impact = sweptImpact(lua, 1, 2, 3, 4, 5, 6, luaL_checknumber(lua, 7), luaL_checknumber(lua, 8),
                                   lua_toboolean(lua, 9) ? 9 : 0, lua_toboolean(lua, 10) ? 10 : 0);
    if (impact.clear) {
        for (int i = 0; i < 5; ++i)
            lua_pushnil(lua);
        lua_pushboolean(lua, true);
        return 6;
    }
    if (impact.hit)
        return pushContact(lua, *impact.hit, false);
    if (!impact.queried)
        return 0;
    for (int i = 0; i < 5; ++i)
        lua_pushnil(lua);
    return 5;
}

Vec pointFromBody(Vec point, const Body &body) {
    auto offset = point - body.start;
    if (body.kind == 1 && body.axisSquared > minimumSquared) {
        const auto along = body.axis.dot(offset);
        if (along > 0)
            offset = offset - body.axis * (along < body.axisSquared ? along / body.axisSquared : 1);
    }
    return offset;
}

void refreshEdge(lua_State *lua, int pair, int a, int b, int col, double ra, double rb) {
    const auto start = vectorField(lua, a), end = vectorField(lua, b);
    if (separatingSide(lua, col, start, end, ra, rb) != 0)
        return;
    const auto body = bodyField(lua, col);
    const auto hit = closest(start, end, body, ra, rb, lua_rawequal(lua, a, b));
    setNumber(lua, pair, "gap", hit.gap);
    if (hit.gap < 0) {
        storeContact(lua, pair, hit);
    } else {
        setFields(lua, pair, "sepX", "sepY", "sepZ", hit.normal);
        setNumber(lua, pair, "plane", supportPlane(lua, col, body, hit.normal));
    }
}

int refreshEdgeLua(lua_State *lua) {
    refreshEdge(lua, 1, 2, 3, 4, luaL_checknumber(lua, 5), luaL_checknumber(lua, 6));
    return 0;
}

Vec direction(Vec value, Vec fallback) {
    const auto squared = value.squared();
    return squared < 1.e-14 ? fallback : value * (1 / std::sqrt(squared));
}

double maxComponent(Vec value) {
    return std::max({std::abs(value.x), std::abs(value.y), std::abs(value.z)});
}

double projectImpact(lua_State *lua, int a, int b, const Body &body, const Contact &impact,
                     double ra, double rb, bool moveParent) {
    const auto first = vectorField(lua, a), last = vectorField(lua, b);
    const auto t = impact.clothPosition;
    const auto d = first + (last - first) * t - body.start - body.axis * impact.bodyPosition;
    const auto n = impact.normal;
    const auto depth = body.radius + ra + t * (rb - ra) - d.x * n.x - d.y * n.y - d.z * n.z;
    return pushContactEdge(lua, a, b, t, n, depth, moveParent);
}

double displacePoint(lua_State *lua, int a, int b, const Body &body, double radius) {
    const auto position = vectorField(lua, b);
    const auto offset = pointFromBody(position, body);
    const auto squared = offset.squared();
    const auto total = radius + body.radius;
    if (squared >= total * total)
        return 0;
    const auto distance = std::sqrt(squared);
    const auto depth = -(distance - radius - body.radius);
    if (depth <= contactSlop)
        return 0;
    const auto normal = distance > 1.e-12 ? Vec{offset.x / distance, offset.y / distance, offset.z / distance} :
                       closest(position, position, body, radius, radius, true).normal;
    return pushContactEdge(lua, a, b, 1, normal, depth, false);
}

double projectPoint(lua_State *lua, int pair, int col) {
    const auto top = lua_gettop(lua);
    const auto a = tableField(lua, pair, "a"), b = tableField(lua, pair, "b");
    const auto radius = numberField(lua, pair, "rB");
    auto body = bodyField(lua, col, true, true);
    double peak = 0;
    if (flagField(lua, col, "inside")) {
        auto offset = vectorField(lua, b) - body.start;
        const auto t = clamp(offset.dot(body.axis) * numericField(lua, col, 7), 0., 1.);
        offset = offset - body.axis * t;
        const auto length = std::sqrt(offset.squared());
        const auto depth = length - std::max(0., body.radius - radius);
        if (depth > contactSlop)
            peak = pushContactEdge(lua, a, b, 1,
                                   {-offset.x / length, -offset.y / length, -offset.z / length}, depth, false);
    } else if (body.kind == 2) {
        const auto d = vectorField(lua, b) - body.start;
        const auto n = body.axis;
        const auto depth = radius + body.radius - d.x * n.x - d.y * n.y - d.z * n.z;
        peak = pushContactEdge(lua, a, b, 1, n, depth, false);
    } else {
        if (const auto point = optionalNumber(lua, pair, "pointV")) {
            const auto normal = namedVector(lua, pair, "px", "py", "pz");
            peak = projectImpact(lua, a, b, body, {1, *point, normal}, radius, radius, false);
        }
        if (peak == 0 && sameField(lua, pair, "tipRevision", b, "revision")) {
            const auto gap = numberField(lua, pair, "tipGap");
            if (gap < -contactSlop)
                peak = pushContactEdge(lua, a, b, 1, namedVector(lua, pair, "tipNX", "tipNY", "tipNZ"), -gap, false);
        } else {
            const auto correction = displacePoint(lua, a, b, body, radius);
            if (correction > peak)
                peak = correction;
        }
    }
    lua_settop(lua, top);
    return peak;
}

void incrementField(lua_State *lua, int row, const char *key) {
    lua_getfield(lua, row, key);
    lua_pushinteger(lua, 1);
    lua_arith(lua, LUA_OPADD);
    lua_setfield(lua, row, key);
}

std::pair<lua_Integer, lua_Integer> pointPass(lua_State *lua, int contacts, lua_Integer start, lua_Integer last) {
    const auto size = lua_rawlen(lua, contacts);
    auto first = last + 1, dirty = first;
    for (std::size_t i = 1; i <= size; ++i) {
        const auto pair = indexedTable(lua, contacts, static_cast<lua_Integer>(i));
        lua_getfield(lua, pair, "node");
        const auto n = luaL_checkinteger(lua, -1);
        lua_pop(lua, 1);
        if (n >= start) {
            const auto body = tableField(lua, pair, "body");
            const auto peak = projectPoint(lua, pair, body);
            lua_pop(lua, 1);
            if (peak > 0) {
                const auto b = tableField(lua, pair, "b");
                incrementField(lua, b, "revision");
                lua_pop(lua, 1);
                dirty = std::min(dirty, n);
                if (peak > contactSlop)
                    first = std::min(first, n);
            }
        }
        lua_pop(lua, 1);
    }
    return {first, dirty};
}

int pointPassLua(lua_State *lua) {
    const auto [first, dirty] = pointPass(lua, 1, luaL_checkinteger(lua, 2), luaL_checkinteger(lua, 3));
    lua_pushinteger(lua, first);
    lua_pushinteger(lua, dirty);
    return 2;
}

int displacePointLua(lua_State *lua) {
    lua_pushnumber(lua, displacePoint(lua, 1, 2, bodyField(lua, 3), luaL_checknumber(lua, 4)));
    return 1;
}

int projectPointLua(lua_State *lua) {
    lua_pushnumber(lua, projectPoint(lua, 1, 2));
    return 1;
}

int projectImpactLua(lua_State *lua) {
    const Contact hit{luaL_checknumber(lua, 4), luaL_checknumber(lua, 5),
                      {luaL_checknumber(lua, 6), luaL_checknumber(lua, 7), luaL_checknumber(lua, 8)}};
    lua_pushnumber(lua, projectImpact(lua, 1, 2, bodyField(lua, 3, true, true), hit,
                                     luaL_checknumber(lua, 9), luaL_checknumber(lua, 10), lua_toboolean(lua, 11)));
    return 1;
}

void carryImpact(lua_State *lua, int pair, int profile, double t, double u, Vec normal) {
    const auto top = lua_gettop(lua);
    const auto a = tableField(lua, pair, "a"), b = tableField(lua, pair, "b"), c = tableField(lua, pair, "body");
    const auto previousBodies = tableField(lua, profile, "oldCols");
    lua_getfield(lua, pair, "collider");
    lua_rawget(lua, previousBodies);
    const auto old = lua_gettop(lua);
    const auto shift = vectorField(lua, c) - vectorField(lua, old) + (vectorField(lua, c, 4) - vectorField(lua, old, 4)) * u;
    const auto travel = shift.dot(normal);
    if (travel > 1.e-8) {
        auto wa = 1 - t;
        const auto a0 = tableField(lua, a, "before"), b0 = tableField(lua, b, "before");
        const auto actualA = (vectorField(lua, a) - vectorField(lua, a0)).dot(normal);
        const auto actualB = (vectorField(lua, b) - vectorField(lua, b0)).dot(normal);
        const auto moveParent = flagField(lua, pair, "moveParent");
        const auto velocityA = namedVector(lua, a, "vx", "vy", "vz");
        const auto velocityB = namedVector(lua, b, "vx", "vy", "vz");
        const auto velA = moveParent ? velocityA.dot(normal) : actualA;
        const auto velB = velocityB.dot(normal);
        const auto gain = std::min(travel, wa * actualA + t * actualB) - wa * velA - t * velB;
        if (!moveParent)
            wa = 0;
        const auto mass = wa * wa + t * t;
        if (gain > 0 && mass >= 1.e-8) {
            const auto impulse = std::min(gain / mass, travel / std::max(wa, t));
            setFields(lua, a, "vx", "vy", "vz", velocityA + normal * (wa * impulse));
            const auto freshB = lua_rawequal(lua, a, b) ? namedVector(lua, b, "vx", "vy", "vz") : velocityB;
            setFields(lua, b, "vx", "vy", "vz", freshB + normal * (t * impulse));
        }
    }
    lua_settop(lua, top);
}

int carryImpactLua(lua_State *lua) {
    carryImpact(lua, 1, 2, luaL_checknumber(lua, 3), luaL_checknumber(lua, 4),
                {luaL_checknumber(lua, 5), luaL_checknumber(lua, 6), luaL_checknumber(lua, 7)});
    return 0;
}

std::optional<Vec> tangentAxis(Vec point, Vec normal, double radius) {
    const auto lengthSquared = point.squared();
    if (lengthSquared < radius * radius || lengthSquared < minimumSquared)
        return {};
    const auto along = point.dot(normal) / lengthSquared;
    const auto tangent = normal - point * along;
    const auto sideSquared = tangent.squared();
    if (sideSquared < 1.e-16)
        return {};
    const auto n = radius / lengthSquared;
    const auto side = std::sqrt(std::max(0., 1 - n * radius) / sideSquared);
    return point * n + tangent * side;
}

struct Plane { Vec normal; double distance; };

std::optional<Plane> tangentPlane(Vec a, const Body &body, double r, Vec normal) {
    const auto point = a - body.start;
    const bool sphere = body.kind == 0 || body.axisSquared < minimumSquared;
    const auto dot = point.dot(normal);
    const auto delta = sphere ? 0. : body.axis.dot(normal);
    const auto clearance = dot - std::max(0., delta);
    if (clearance >= r)
        return Plane{normal, clearance};
    if (dot < r) {
        const auto tangent = tangentAxis(point, normal, r);
        if (tangent && (sphere || tangent->dot(body.axis) <= 0))
            return Plane{*tangent, r};
    }
    if (sphere)
        return {};
    if (dot - delta < r) {
        const auto tangent = tangentAxis(point - body.axis, normal, r);
        if (tangent && tangent->dot(body.axis) >= 0)
            return Plane{*tangent, r};
    }
    const auto v = point.dot(body.axis) / body.axisSquared, nd = delta / body.axisSquared;
    const auto tangent = tangentAxis(point - body.axis * v, normal - body.axis * nd, r);
    return tangent ? std::optional<Plane>({*tangent, r}) : std::nullopt;
}

void fitContactCone(lua_State *lua, int fit, int ch, int states, lua_Integer n, Vec normal) {
    lua_pushvalue(lua, fit);
    lua_pushvalue(lua, ch);
    lua_pushvalue(lua, states);
    lua_pushinteger(lua, n);
    lua_pushnumber(lua, normal.x);
    lua_pushnumber(lua, normal.y);
    lua_pushnumber(lua, normal.z);
    lua_call(lua, 6, 0);
}

int particleFrame(lua_State *lua, int particle) {
    const auto frame = tableField(lua, particle, "animation");
    if (lua_toboolean(lua, frame))
        return frame;
    lua_pop(lua, 1);
    lua_pushvalue(lua, particle);
    return lua_gettop(lua);
}

double separateEdge(lua_State *lua, int ch, int states, int pair, bool terminal, int fit) {
    const auto depth = -numberField(lua, pair, "gap");
    if (depth <= contactSlop)
        return 0;
    const auto top = lua_gettop(lua);
    const auto t = numberField(lua, pair, "s");
    const auto normal = namedVector(lua, pair, "x", "y", "z");
    const auto a = tableField(lua, pair, "a"), b = tableField(lua, pair, "b");
    const auto moveParent = flagField(lua, pair, "moveParent");
    if (!terminal) {
        const auto peak = pushContactEdge(lua, a, b, t, normal, depth, moveParent);
        lua_settop(lua, top);
        return peak;
    }
    const auto c = tableField(lua, pair, "body");
    const auto n = static_cast<lua_Integer>(numberField(lua, pair, "node"));
    const auto originalA = vectorField(lua, a), originalB = vectorField(lua, b);
    int ancestor = 0;
    if (moveParent) {
        ancestor = indexedTable(lua, states, n - 2);
        const auto frame = particleFrame(lua, a);
        const auto length = numberField(lua, frame, "length");
        const auto parent = vectorField(lua, ancestor);
        const auto wa = 1 - t;
        const auto turn = (originalA - parent).dot(normal) / std::max(1.e-8, length);
        const auto mass = wa * wa + t * t;
        const auto movable = mass - wa * wa * std::min(1., turn * turn);
        pushContactEdge(lua, a, b, t, normal, depth * std::min(2., mass / std::max(1.e-8, movable)), true);
        const auto fallback = namedVector(lua, frame, "ux", "uy", "uz");
        setVector(lua, a, parent + direction(vectorField(lua, a) - parent, fallback) * length);
        lua_pop(lua, 1);
        fitContactCone(lua, fit, ch, states, n - 1, normal);
    }
    const auto body = bodyField(lua, c);
    const auto ra = numberField(lua, pair, "rA"), r = body.radius + ra;
    auto parent = vectorField(lua, a);
    auto plane = tangentPlane(parent, body, r, normal);
    if (!plane && moveParent) {
        const auto hit = closest(parent, parent, body, ra, ra, true);
        if (hit.gap < 0) {
            pushContactEdge(lua, ancestor, a, 1, hit.normal, -hit.gap + 1.e-9, false);
            parent = vectorField(lua, a);
            plane = tangentPlane(parent, body, r, normal);
        }
    }
    if (plane) {
        const auto frame = particleFrame(lua, b);
        const auto fallback = namedVector(lua, frame, "ux", "uy", "uz");
        const auto delta = direction(vectorField(lua, b) - parent, fallback) * numberField(lua, frame, "length");
        lua_pop(lua, 1);
        setVector(lua, b, parent + delta);
        const auto shift = body.radius + numberField(lua, pair, "rB") - plane->distance - delta.dot(plane->normal);
        if (shift > 0)
            pushContactEdge(lua, a, b, 1, plane->normal, shift, false);
        fitContactCone(lua, fit, ch, states, n, plane->normal);
    } else if (!moveParent) {
        const auto peak = pushContactEdge(lua, a, b, t, normal, depth, false);
        lua_settop(lua, top);
        return peak;
    }
    const auto peak = std::max(maxComponent(vectorField(lua, a) - originalA), maxComponent(vectorField(lua, b) - originalB));
    lua_settop(lua, top);
    return peak;
}

int separateEdgeLua(lua_State *lua) {
    lua_pushnumber(lua, separateEdge(lua, 1, 2, 3, lua_toboolean(lua, 4), lua_upvalueindex(1)));
    return 1;
}

int bindSeparateEdgeLua(lua_State *lua) {
    luaL_checktype(lua, 1, LUA_TFUNCTION);
    lua_pushvalue(lua, 1);
    lua_pushcclosure(lua, separateEdgeLua, 1);
    return 1;
}

Vec rotateOffset(lua_State *lua, int overrides, int shape, int bone, int offset) {
    lua_rawgeti(lua, shape, bone);
    lua_rawget(lua, overrides);
    const auto pose = lua_gettop(lua);
    const auto q = vectorField(lua, pose, 4);
    const auto w = numericField(lua, pose, 7);
    lua_pop(lua, 1);
    const auto v = vectorField(lua, shape, offset);
    const auto cross = q.cross(v) * 2;
    // Keep the solver's addition order for stable contact thresholds.
    return {v.x + w * cross.x + q.y * cross.z - q.z * cross.y,
            v.y + w * cross.y + q.z * cross.x - q.x * cross.z,
            v.z + w * cross.z + q.x * cross.y - q.y * cross.x};
}

std::pair<Vec, Vec> dynamicEndpoints(lua_State *lua, int bar, int overrides) {
    const int top = lua_gettop(lua);
    const auto shape = tableField(lua, bar, "shape");
    const auto ownerA = tableField(lua, bar, "ownerA");
    const auto ownerB = tableField(lua, bar, "ownerB");
    const auto kind = numericField(lua, shape, 10);
    auto a = vectorField(lua, ownerA);
    Vec b;
    if (flagField(lua, bar, "atJoints")) {
        b = kind == 0 ? a : vectorField(lua, ownerB);
    } else {
        if (flagField(lua, bar, "offsetA"))
            a = a + rotateOffset(lua, overrides, shape, 1, 3);
        if (kind == 0) {
            b = a;
        } else if (kind == 1) {
            b = vectorField(lua, ownerB);
            if (flagField(lua, bar, "rotateB"))
                b = b + rotateOffset(lua, overrides, shape, 2, 6);
        } else {
            b = rotateOffset(lua, overrides, shape, 1, 6);
        }
    }
    lua_settop(lua, top);
    return {a, b};
}

int dynamicEndpointsLua(lua_State *lua) {
    const auto [a, b] = dynamicEndpoints(lua, 1, 2);
    setVector(lua, 3, a);
    setVector(lua, 4, b);
    return 0;
}

bool valueField(lua_State *lua, int row, int field) {
    lua_rawgeti(lua, row, field);
    const bool present = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return present;
}

double callPush(lua_State *lua, int callback, int bar, int col, double t, Vec normal, double depth) {
    lua_pushvalue(lua, callback);
    lua_pushvalue(lua, bar);
    if (col)
        lua_pushvalue(lua, col);
    lua_pushnumber(lua, t);
    lua_pushnumber(lua, normal.x);
    lua_pushnumber(lua, normal.y);
    lua_pushnumber(lua, normal.z);
    lua_pushnumber(lua, depth);
    lua_call(lua, col ? 7 : 6, 1);
    const auto peak = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return peak;
}

double dynamicBody(lua_State *lua, int bar, int col, int old, bool sweep, int witness, int pushDynamic, int pushBody) {
    const auto top = lua_gettop(lua);
    const auto a = tableField(lua, bar, "a"), b = tableField(lua, bar, "b");
    const auto shape = tableField(lua, bar, "shape");
    const auto r = numericField(lua, shape, 9);
    const auto body = bodyField(lua, col, true, true);
    const auto result = [&]() -> double {
        if (body.kind == 2 || flagField(lua, col, "inside")) {
            // Read each endpoint after applying the previous correction. A
            // one-owner primitive moves both of them with the same joint.
            double worst = 0;
            const auto last = numericField(lua, shape, 10) == 0 ? 0 : 1;
            for (int i = 0; i <= last; ++i) {
                const auto point = vectorField(lua, i == 0 ? a : b);
                auto normal = body.axis;
                double depth;
                if (body.kind == 2) {
                    const auto d = point - body.start;
                    depth = r - d.x * normal.x - d.y * normal.y - d.z * normal.z;
                } else {
                    const auto hit = closest(point, point, body, r, r, true);
                    normal = {-hit.normal.x, -hit.normal.y, -hit.normal.z};
                    depth = hit.gap + 2 * r;
                }
                if (depth > 0)
                    worst = std::max(worst, callPush(lua, pushDynamic, bar, 0, i, normal, depth));
            }
            return worst;
        }

        const auto lastA = tableField(lua, bar, "lastA");
        if (sweep && valueField(lua, lastA, 1) && valueField(lua, old, 1)) {
            clearField(lua, witness, "gap");
            if (flagField(lua, bar, "relax"))
                copyField(lua, witness, "contactCycle", tableField(lua, bar, "p"), "dynamicCycle");
            const auto lastB = tableField(lua, bar, "lastB");
            const auto impact = sweptImpact(lua, lastA, lastB, a, b, old, col, r, r, witness);
            if (impact.clear)
                return 0;
            if (impact.hit) {
                const auto start = vectorField(lua, a), end = vectorField(lua, b);
                const auto &hit = *impact.hit;
                const auto n = hit.normal;
                const auto d = start + (end - start) * hit.clothPosition - body.start - body.axis * hit.bodyPosition;
                const auto depth = r + body.radius - d.x * n.x - d.y * n.y - d.z * n.z;
                const auto applied = callPush(lua, pushBody, bar, col, hit.clothPosition, n, depth);
                if (applied > 0)
                    return applied;
            } else if (const auto gap = optionalNumber(lua, witness, "gap")) {
                if (*gap < 0)
                    return callPush(lua, pushBody, bar, col, numberField(lua, witness, "s"),
                                    namedVector(lua, witness, "x", "y", "z"), -*gap);
                return 0;
            }
        } else if (flagField(lua, witness, "sepX")) {
            const auto normal = namedVector(lua, witness, "sepX", "sepY", "sepZ");
            if (support(vectorField(lua, a), vectorField(lua, b), body, r, r, normal, !lua_rawequal(lua, a, b)) >
                numberField(lua, col, "worldRoundoff") + contactSlop)
                return 0;
        }

        const auto start = vectorField(lua, a), end = vectorField(lua, b);
        if (separatingSide(lua, col, start, end, r, r) != 0)
            return 0;
        const auto hit = closest(start, end, body, r, r, lua_rawequal(lua, a, b));
        if (hit.gap > numberField(lua, col, "contactPad"))
            setFields(lua, witness, "sepX", "sepY", "sepZ", hit.normal);
        if (hit.gap >= 0)
            return 0;
        auto depth = -hit.gap;
        if (flagField(lua, bar, "relax")) {
            const auto profile = tableField(lua, bar, "p");
            if (flagField(lua, profile, "fastBody") && optionalNumber(lua, profile, "groupPass") == 2 &&
                depth > 1.e-6 && depth < .001 && sameField(lua, witness, "contactCycle", profile, "dynamicCycle")) {
                const auto previousGap = optionalNumber(lua, witness, "gap");
                if (previousGap && depth < -*previousGap * .75 &&
                    hit.normal.dot(namedVector(lua, witness, "x", "y", "z")) > .9999 &&
                    std::abs(hit.clothPosition - numberField(lua, witness, "s")) < .01)
                    depth += std::min({.00025, depth, depth * depth / (-*previousGap - depth)});
            }
        }
        return callPush(lua, pushBody, bar, col, hit.clothPosition, hit.normal, depth);
    }();
    lua_settop(lua, top);
    return result;
}

bool overlaps(lua_State *lua, int box, Vec lo, Vec hi) {
    return lo.z <= numericField(lua, box, 6) && hi.z >= numericField(lua, box, 3) &&
           lo.x <= numericField(lua, box, 4) && hi.x >= numericField(lua, box, 1) &&
           lo.y <= numericField(lua, box, 5) && hi.y >= numericField(lua, box, 2);
}

bool contains(const Bounds &box, Vec point) {
    return point.x >= box[0] && point.x <= box[3] && point.y >= box[1] && point.y <= box[4] &&
           point.z >= box[2] && point.z <= box[5];
}

bool equalsField(lua_State *lua, int row, const char *key, int value) {
    lua_getfield(lua, row, key);
    const bool equal = lua_rawequal(lua, -1, value);
    lua_pop(lua, 1);
    return equal;
}

void setValue(lua_State *lua, int row, const char *key, int value) {
    lua_pushvalue(lua, value);
    lua_setfield(lua, row, key);
}

bool sameVersion(lua_State *lua, int bar, const char *versionField, int owner) {
    const auto chain = tableField(lua, owner, "dynamicChain");
    const auto same = sameField(lua, bar, versionField, chain, "dynamicVersion");
    lua_pop(lua, 1);
    return same;
}

void storeVersion(lua_State *lua, int bar, const char *versionField, int owner) {
    const auto chain = tableField(lua, owner, "dynamicChain");
    copyField(lua, bar, versionField, chain, "dynamicVersion");
    lua_pop(lua, 1);
}

Bounds sweptBarBounds(Vec a, Vec b, double margin) {
    return {std::min(a.x, b.x) - margin, std::min(a.y, b.y) - margin, std::min(a.z, b.z) - margin,
            std::max(a.x, b.x) + margin, std::max(a.y, b.y) + margin, std::max(a.z, b.z) + margin};
}

void includePoint(Bounds &box, Vec point) {
    box[0] = std::min(box[0], point.x);
    box[1] = std::min(box[1], point.y);
    box[2] = std::min(box[2], point.z);
    box[3] = std::max(box[3], point.x);
    box[4] = std::max(box[4], point.y);
    box[5] = std::max(box[5], point.z);
}

void extendBounds(Bounds &box, double padding) {
    for (int i = 0; i < 3; ++i) {
        box[i] -= padding;
        box[i + 3] += padding;
    }
}

lua_Integer integerField(lua_State *lua, int row, const char *key) {
    lua_getfield(lua, row, key);
    const auto integer = luaL_checkinteger(lua, -1);
    lua_pop(lua, 1);
    return integer;
}

void setInteger(lua_State *lua, int row, const char *key, lua_Integer value) {
    lua_pushinteger(lua, value);
    lua_setfield(lua, row, key);
}

void setInteger(lua_State *lua, int row, lua_Integer key, lua_Integer value) {
    lua_pushinteger(lua, value);
    lua_rawseti(lua, row, key);
}

lua_Integer arrayInteger(lua_State *lua, int table, lua_Integer i) {
    lua_rawgeti(lua, table, i);
    const auto value = luaL_checkinteger(lua, -1);
    lua_pop(lua, 1);
    return value;
}

lua_Integer sequenceLength(lua_State *lua, int row) {
    return static_cast<lua_Integer>(lua_rawlen(lua, row));
}

void trim(lua_State *lua, int row, lua_Integer count) {
    const auto size = sequenceLength(lua, row);
    for (auto i = count + 1; i <= size; ++i) {
        lua_pushnil(lua);
        lua_rawseti(lua, row, i);
    }
}

void updateDynamicPoint(lua_State *lua, int point) {
    const auto top = lua_gettop(lua);
    const auto watchers = tableField(lua, point, "watch");
    if (lua_toboolean(lua, watchers)) {
        const auto xyz = vectorField(lua, point);
        const auto pastX = optionalNumber(lua, point, "bx");
        if (!pastX || std::abs(xyz.x - *pastX) > .015 || std::abs(xyz.y - numberField(lua, point, "by")) > .015 ||
            std::abs(xyz.z - numberField(lua, point, "bz")) > .015) {
            setFields(lua, point, "bx", "by", "bz", xyz);
            const auto length = sequenceLength(lua, watchers);
            for (lua_Integer i = 1; i <= length; ++i) {
                const auto bar = indexedTable(lua, watchers, i);
                const auto box = tableField(lua, bar, "bounds");
                if (valueField(lua, box, 1) && !flagField(lua, bar, "stale")) {
                    const auto included = tableField(lua, bar, "included");
                    lua_pushvalue(lua, point);
                    lua_rawget(lua, included);
                    const auto version = lua_gettop(lua);
                    if (!equalsField(lua, bar, "setVersion", version)) {
                        const auto shape = tableField(lua, bar, "shape");
                        const auto margin = .015 + numberField(lua, point, "r") + numericField(lua, shape, 9);
                        auto padded = readBounds(lua, box);
                        extendBounds(padded, margin);
                        if (contains(padded, xyz))
                            setFlag(lua, bar, "stale", true);
                    }
                }
                lua_settop(lua, watchers);
            }
        }
    }
    lua_settop(lua, top);
}

void dynamicNear(lua_State *lua, int bar, int profile, bool sweep) {
    const auto top = lua_gettop(lua);
    const auto a = vectorField(lua, tableField(lua, bar, "a")), b = vectorField(lua, tableField(lua, bar, "b"));
    const auto box = tableField(lua, bar, "bounds");
    const bool haveBox = valueField(lua, box, 1);
    auto fat = haveBox ? readBounds(lua, box) : Bounds{};
    const bool stale = flagField(lua, bar, "stale");
    const bool sameGeneration = sameField(lua, bar, "bodyGeneration", profile, "generation");
    if (!sweep && !stale && sameGeneration && haveBox && contains(fat, a) && contains(fat, b)) {
        lua_settop(lua, top);
        return;
    }
    auto swept = sweptBarBounds(a, b, 0);
    if (sweep) {
        const auto previousA = tableField(lua, bar, "lastA");
        if (valueField(lua, previousA, 1)) {
            includePoint(swept, vectorField(lua, previousA));
            includePoint(swept, vectorField(lua, tableField(lua, bar, "lastB")));
        }
    }
    const bool rebuild = !haveBox || !contains(fat, {swept[0], swept[1], swept[2]}) ||
                        !contains(fat, {swept[3], swept[4], swept[5]});
    if (!rebuild && !stale && sameGeneration) {
        lua_settop(lua, top);
        return;
    }
    if (rebuild) {
        fat = swept;
        extendBounds(fat, .012);
        writeBounds(lua, box, fat);
    }
    const auto shape = tableField(lua, bar, "shape");
    extendBounds(fat, numericField(lua, shape, 9));
    if (!flagField(lua, bar, "scanHits") && (rebuild || stale)) {
        clearField(lua, bar, "stale");
        incrementField(lua, bar, "setVersion");
        const auto version = tableField(lua, bar, "setVersion");
        const auto near = tableField(lua, bar, "nearby");
        const auto hits = tableField(lua, bar, "hits");
        const auto included = tableField(lua, bar, "included");
        const auto length = sequenceLength(lua, hits);
        lua_Integer count = 0;
        for (lua_Integer i = 1; i <= length; ++i) {
            const auto point = indexedTable(lua, hits, i);
            const auto state = tableField(lua, point, "state");
            auto bounds = fat;
            extendBounds(bounds, numberField(lua, point, "radius") + .015);
            if (contains(bounds, namedVector(lua, state, "bx", "by", "bz"))) {
                setInteger(lua, near, ++count, i);
                lua_pushvalue(lua, state);
                lua_pushvalue(lua, version);
                lua_rawset(lua, included);
            }
            lua_settop(lua, included);
        }
        trim(lua, near, count);
    }
    if (flagField(lua, bar, "scanBodies")) {
        copyField(lua, bar, "bodyGeneration", profile, "generation");
    } else if (rebuild || !sameGeneration) {
        copyField(lua, bar, "bodyGeneration", profile, "generation");
        const auto near = tableField(lua, bar, "nearBodies");
        const auto bodies = tableField(lua, bar, "bodies");
        const auto allBounds = tableField(lua, profile, "fat");
        const auto length = sequenceLength(lua, bodies);
        lua_Integer count = 0;
        for (lua_Integer i = 1; i <= length; ++i) {
            const auto bound = indexedTable(lua, allBounds, arrayInteger(lua, bodies, i));
            if (!valueField(lua, bound, 1) || overlaps(lua, bound, {fat[0], fat[1], fat[2]}, {fat[3], fat[4], fat[5]}))
                setInteger(lua, near, ++count, i);
            lua_pop(lua, 1);
        }
        trim(lua, near, count);
    }
    lua_settop(lua, top);
}

void bodyNeighbours(lua_State *lua, int bar, int p, bool sweep, int cycle, Vec a, Vec b, int bodies) {
    const auto top = lua_gettop(lua);
    const auto box = tableField(lua, bar, "bodyBox");
    const auto lastA = tableField(lua, bar, "lastA");
    if (sweep) lua_rawgeti(lua, lastA, 1);
    else lua_pushboolean(lua, false);
    const auto previous = lua_gettop(lua);
    const bool hasPrevious = lua_toboolean(lua, previous);
    if (equalsField(lua, bar, "boxCycle", cycle) && (!hasPrevious || equalsField(lua, bar, "forSweep", previous))) {
        const auto fat = readBounds(lua, box);
        if (contains(fat, a) && contains(fat, b)) {
            lua_settop(lua, top);
            return;
        }
    }
    auto swept = sweptBarBounds(a, b, 0);
    if (hasPrevious) {
        includePoint(swept, vectorField(lua, lastA));
        includePoint(swept, vectorField(lua, tableField(lua, bar, "lastB")));
    }
    extendBounds(swept, .004);
    writeBounds(lua, box, swept);
    setValue(lua, bar, "boxCycle", cycle);
    setValue(lua, bar, "forSweep", previous);
    extendBounds(swept, numericField(lua, tableField(lua, bar, "shape"), 9) + contactSlop);
    const auto mask = tableField(lua, bar, "bodyMask");
    const auto terminal = tableField(lua, mask, "terminal"), full = tableField(lua, mask, "swept");
    const auto length = sequenceLength(lua, bodies);
    if (!equalsField(lua, mask, "cycle", cycle)) {
        const auto cols = tableField(lua, p, "cols");
        for (lua_Integer i = 1; i <= length; ++i) {
            const auto col = indexedTable(lua, cols, arrayInteger(lua, bodies, i));
            lua_getfield(lua, col, "box");
            lua_rawseti(lua, terminal, i);
            lua_getfield(lua, col, "bounds");
            lua_rawseti(lua, full, i);
            lua_pop(lua, 1);
        }
        lua_pop(lua, 1);
        setValue(lua, mask, "cycle", cycle);
    }
    const auto localBodies = tableField(lua, bar, "localBodies");
    lua_Integer count = 0;
    for (lua_Integer i = 1; i <= length; ++i) {
        const auto bound = indexedTable(lua, hasPrevious ? full : terminal, i);
        if (!lua_toboolean(lua, bound) || overlaps(lua, bound, {swept[0], swept[1], swept[2]}, {swept[3], swept[4], swept[5]}))
            setInteger(lua, localBodies, ++count, i);
        lua_pop(lua, 1);
    }
    setInteger(lua, bar, "localCount", count);
    lua_settop(lua, top);
}

double projectBodyEntry(lua_State *lua, int bar, int bodies, lua_Integer index, int cols, int oldCols,
                        bool sweep, int pushDynamic, int pushBody) {
    const auto top = lua_gettop(lua);
    const auto id = arrayInteger(lua, bodies, index);
    const auto col = indexedTable(lua, cols, id), old = indexedTable(lua, oldCols, id);
    const auto witness = indexedTable(lua, tableField(lua, bar, "witnesses"), id);
    const auto result = dynamicBody(lua, bar, col, old, sweep, witness, pushDynamic, pushBody);
    lua_settop(lua, top);
    return result;
}

double projectBodyOnly(lua_State *lua, int p, int over, bool sweep, int pushDynamic, int pushBody) {
    const auto top = lua_gettop(lua);
    const auto cycle = tableField(lua, p, "dynamicCycle");
    const auto bars = tableField(lua, p, "activeDynamic");
    const auto cols = tableField(lua, p, "cols"), oldCols = tableField(lua, p, "oldCols");
    double residual = 0;
    const auto length = sequenceLength(lua, bars);
    for (lua_Integer n = 1; n <= length; ++n) {
        const auto bar = indexedTable(lua, bars, n);
        const auto ownerA = tableField(lua, bar, "ownerA"), ownerB = tableField(lua, bar, "ownerB");
        if (!equalsField(lua, bar, "cleanCycle", cycle) || !sameField(lua, bar, "revA", ownerA, "revision") ||
            !sameField(lua, bar, "revB", ownerB, "revision") ||
            (flagField(lua, bar, "rotateA") && !sameVersion(lua, bar, "frameA", ownerA)) ||
            (flagField(lua, bar, "rotateB") && !sameVersion(lua, bar, "frameB", ownerB))) {
            const auto pointA = tableField(lua, bar, "a"), pointB = tableField(lua, bar, "b");
            const auto [a, b] = dynamicEndpoints(lua, bar, over);
            setVector(lua, pointA, a);
            setVector(lua, pointB, b);
            if (flagField(lua, bar, "paired"))
                clearField(lua, bar, "lastT");
            const auto bodies = tableField(lua, bar, "bodies");
            bodyNeighbours(lua, bar, p, sweep, cycle, a, b, bodies);
            const auto box = readBounds(lua, tableField(lua, bar, "bodyBox"));
            const auto localBodies = tableField(lua, bar, "localBodies");
            const auto count = integerField(lua, bar, "localCount");
            bool moved = false;
            for (lua_Integer cursor = 1; cursor <= count; ++cursor) {
                const auto index = arrayInteger(lua, localBodies, cursor);
                const auto push = projectBodyEntry(lua, bar, bodies, index, cols, oldCols, sweep, pushDynamic, pushBody);
                if (push > 0) {
                    moved = true;
                    residual = std::max(residual, push);
                    if (!contains(box, vectorField(lua, pointA)) || !contains(box, vectorField(lua, pointB))) {
                        const auto limit = sequenceLength(lua, bodies);
                        for (auto j = index + 1; j <= limit; ++j)
                            residual = std::max(residual, projectBodyEntry(lua, bar, bodies, j, cols, oldCols, sweep, pushDynamic, pushBody));
                        break;
                    }
                }
            }
            if (moved) {
                clearField(lua, bar, "cleanCycle");
            } else {
                setValue(lua, bar, "cleanCycle", cycle);
                copyField(lua, bar, "revA", ownerA, "revision");
                copyField(lua, bar, "revB", ownerB, "revision");
                storeVersion(lua, bar, "frameA", ownerA);
                storeVersion(lua, bar, "frameB", ownerB);
            }
        }
        lua_settop(lua, oldCols);
    }
    lua_settop(lua, top);
    return residual;
}

bool unchangedBar(lua_State *lua, int bar, int cycle, int a, int b, int hits) {
    if (!equalsField(lua, bar, "cycle", cycle) || flagField(lua, bar, "stale") ||
        (flagField(lua, bar, "rotateA") && !sameVersion(lua, bar, "frameA", a)) ||
        (flagField(lua, bar, "rotateB") && !sameVersion(lua, bar, "frameB", b)) ||
        !sameField(lua, bar, "seenA", a, "revision") || !sameField(lua, bar, "seenB", b, "revision"))
        return false;
    const auto top = lua_gettop(lua);
    const auto nearby = tableField(lua, bar, "nearby");
    const auto observed = tableField(lua, bar, "observed");
    const auto length = sequenceLength(lua, nearby);
    bool unchanged = true;
    for (lua_Integer i = 1; i <= length; ++i) {
        const auto id = arrayInteger(lua, nearby, i);
        const auto state = tableField(lua, indexedTable(lua, hits, id), "state");
        const auto previous = indexedTable(lua, observed, id);
        unchanged = equalsField(lua, state, "revision", previous);
        lua_settop(lua, observed);
        if (!unchanged)
            break;
    }
    lua_settop(lua, top);
    return unchanged;
}

void observeBar(lua_State *lua, int bar, int cycle, int a, int b, int hits) {
    const auto top = lua_gettop(lua);
    setValue(lua, bar, "cycle", cycle);
    copyField(lua, bar, "seenA", a, "revision");
    copyField(lua, bar, "seenB", b, "revision");
    storeVersion(lua, bar, "frameA", a);
    storeVersion(lua, bar, "frameB", b);
    const auto nearby = tableField(lua, bar, "nearby");
    const auto observed = tableField(lua, bar, "observed");
    const auto length = sequenceLength(lua, nearby);
    for (lua_Integer i = 1; i <= length; ++i) {
        const auto id = arrayInteger(lua, nearby, i);
        const auto state = tableField(lua, indexedTable(lua, hits, id), "state");
        lua_getfield(lua, state, "revision");
        lua_rawseti(lua, observed, id);
        lua_settop(lua, observed);
    }
    lua_settop(lua, top);
}

void callTranslate(lua_State *lua, int callback, int node, Vec delta, int profile) {
    lua_pushvalue(lua, callback);
    lua_pushvalue(lua, node);
    lua_pushnumber(lua, delta.x);
    lua_pushnumber(lua, delta.y);
    lua_pushnumber(lua, delta.z);
    lua_pushvalue(lua, profile);
    lua_call(lua, 5, 0);
}

double fitReachableBar(lua_State *lua, int bar, int a, int b, int translate) {
    const auto top = lua_gettop(lua);
    const auto profile = tableField(lua, bar, "p");
    double residual = 0;
    for (const auto node : {a, b}) {
        const auto index = integerField(lua, node, "dynamicIndex");
        if (index > 1) {
            const auto chain = tableField(lua, node, "dynamicChain");
            const auto parent = indexedTable(lua, chain, index - 1);
            const auto frame = particleFrame(lua, node);
            const auto offset = vectorField(lua, node) - vectorField(lua, parent);
            const auto length = std::sqrt(offset.squared());
            const auto delta = numberField(lua, frame, "length") - length;
            if (length > contactSlop && std::abs(delta) > contactSlop) {
                callTranslate(lua, translate, node, offset * (delta / length), profile);
                residual = std::max(residual, std::abs(delta));
            }
            lua_settop(lua, profile);
        }
    }
    lua_settop(lua, top);
    return residual;
}

double callProjectParticles(lua_State *lua, int callback, int bar) {
    lua_pushvalue(lua, callback);
    lua_pushvalue(lua, bar);
    lua_call(lua, 1, 1);
    const auto moved = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return moved;
}

int projectDynamicLua(lua_State *lua) {
    constexpr int p = 1, over = 2;
    const int pushDynamic = lua_upvalueindex(1), pushBody = lua_upvalueindex(2);
    const int particles = lua_upvalueindex(3), translate = lua_upvalueindex(4);
    const bool sweep = lua_toboolean(lua, 3);
    luaL_checkstack(lua, 56, "IAS dynamic contacts");
    if (flagField(lua, p, "fastBody")) {
        lua_pushnumber(lua, projectBodyOnly(lua, p, over, sweep, pushDynamic, pushBody));
        return 1;
    }
    if (flagField(lua, p, "dynamic")) {
        const auto watch = tableField(lua, p, "dynamicWatch");
        const auto length = sequenceLength(lua, watch);
        for (lua_Integer i = 1; i <= length; ++i) {
            updateDynamicPoint(lua, indexedTable(lua, watch, i));
            lua_pop(lua, 1);
        }
        lua_pop(lua, 1);
    }
    double residual = 0;
    const auto bars = tableField(lua, p, "activeDynamic");
    const auto cycle = tableField(lua, p, "dynamicCycle");
    const auto cols = tableField(lua, p, "cols"), oldCols = tableField(lua, p, "oldCols");
    const auto count = sequenceLength(lua, bars);
    const bool dynamicOnly = flagField(lua, p, "dynamicOnly");
    for (lua_Integer i = 1; i <= count; ++i) {
        const auto bar = indexedTable(lua, bars, i);
        const auto ownerA = tableField(lua, bar, "ownerA"), ownerB = tableField(lua, bar, "ownerB");
        const auto hits = tableField(lua, bar, "hits");
        if (!dynamicOnly || !unchangedBar(lua, bar, cycle, ownerA, ownerB, hits)) {
            const bool paired = flagField(lua, bar, "paired");
            if (paired && !flagField(lua, tableField(lua, bar, "p"), "dynamicOnly") && !sweep)
                residual = std::max(residual, fitReachableBar(lua, bar, ownerA, ownerB, translate));
            const auto [a, b] = dynamicEndpoints(lua, bar, over);
            setVector(lua, tableField(lua, bar, "a"), a);
            setVector(lua, tableField(lua, bar, "b"), b);
            if (!flagField(lua, bar, "scan"))
                dynamicNear(lua, bar, p, sweep);
            double peak = sequenceLength(lua, hits) > 0 ? callProjectParticles(lua, particles, bar) : 0;
            const auto bodies = tableField(lua, bar, "bodies");
            const auto length = sequenceLength(lua, bodies);
            if (length > 0 && !(flagField(lua, ownerA, "pinned") && flagField(lua, ownerB, "pinned"))) {
                if (paired)
                    clearField(lua, bar, "lastT");
                bool scan = flagField(lua, bar, "scanBodies");
                if (!scan && peak > 0)
                    dynamicNear(lua, bar, p, sweep);
                const auto near = tableField(lua, bar, "nearBodies");
                const auto nearby = sequenceLength(lua, near);
                lua_Integer cursor = 1, last = 0;
                while (scan ? last < length : cursor <= nearby) {
                    const auto index = scan ? last + 1 : arrayInteger(lua, near, cursor);
                    if (index > length)
                        break;
                    last = index;
                    ++cursor;
                    const auto moved = projectBodyEntry(lua, bar, bodies, index, cols, oldCols, sweep, pushDynamic, pushBody);
                    if (moved > 0) {
                        scan = true;
                        peak = std::max(peak, moved);
                    }
                }
            }
            residual = std::max(residual, peak);
            if (dynamicOnly) {
                if (peak > 0)
                    clearField(lua, bar, "cycle");
                else
                    observeBar(lua, bar, cycle, ownerA, ownerB, hits);
            }
        }
        lua_settop(lua, oldCols);
    }
    lua_pushnumber(lua, residual);
    return 1;
}

int bindProjectDynamicLua(lua_State *lua) {
    for (int i = 1; i <= 4; ++i) {
        luaL_checktype(lua, i, LUA_TFUNCTION);
        lua_pushvalue(lua, i);
    }
    lua_pushcclosure(lua, projectDynamicLua, 4);
    return 1;
}

int validTailLua(lua_State *lua) {
    const auto pad = luaL_checknumber(lua, 4);
    const auto cols = tableField(lua, 1, "cols");
    const auto count = lua_rawlen(lua, 2);
    for (std::size_t index = 1; index <= count; ++index) {
        lua_rawgeti(lua, 2, index);
        const auto row = lua_gettop(lua);
        const auto newA = tableField(lua, row, "newA");
        const auto newB = tableField(lua, row, "newB");
        const auto bar = tableField(lua, row, "bar");
        Vec a, b;
        if (lua_toboolean(lua, bar)) {
            const auto endpoints = dynamicEndpoints(lua, bar, 3);
            a = endpoints.first;
            b = endpoints.second;
            setVector(lua, newA, a);
            setVector(lua, newB, b);
        } else {
            a = vectorField(lua, newA);
            b = vectorField(lua, newB);
        }
        const auto oldA = tableField(lua, row, "oldA");
        const auto oldB = tableField(lua, row, "oldB");
        const auto oa = vectorField(lua, oldA), ob = vectorField(lua, oldB);
        const auto ra = numberField(lua, row, "ra"), rb = numberField(lua, row, "rb");
        const auto r = std::max(ra, rb) + pad;
        const Vec lo{std::min({oa.x, ob.x, a.x, b.x}) - r, std::min({oa.y, ob.y, a.y, b.y}) - r,
                     std::min({oa.z, ob.z, a.z, b.z}) - r};
        const Vec hi{std::max({oa.x, ob.x, a.x, b.x}) + r, std::max({oa.y, ob.y, a.y, b.y}) + r,
                     std::max({oa.z, ob.z, a.z, b.z}) + r};
        const auto gaps = tableField(lua, row, "gaps");
        const auto bodies = tableField(lua, row, "bodies");
        const auto bodyCount = lua_rawlen(lua, bodies);
        for (std::size_t i = 1; i <= bodyCount; ++i) {
            lua_rawgeti(lua, bodies, i);
            const auto id = lua_gettop(lua);
            lua_pushvalue(lua, id);
            lua_rawget(lua, cols);
            const auto col = lua_gettop(lua);
            const auto box = tableField(lua, col, "box");
            if (overlaps(lua, box, lo, hi)) {
                const auto body = bodyField(lua, col);
                const bool oldPoint = lua_rawequal(lua, oldA, oldB);
                lua_pushvalue(lua, id);
                lua_rawget(lua, gaps);
                double gap;
                if (lua_toboolean(lua, -1)) {
                    gap = luaL_checknumber(lua, -1);
                } else {
                    gap = std::min(pad, closest(oa, ob, body, ra, rb, oldPoint).gap);
                    lua_pushvalue(lua, id);
                    lua_pushnumber(lua, gap);
                    lua_rawset(lua, gaps);
                }
                const auto hit = closest(a, b, body, ra, rb, lua_rawequal(lua, newA, newB));
                if (hit.gap < gap - contactSlop ||
                    support(oa, ob, body, ra, rb, hit.normal, !oldPoint || ra != rb) < gap - contactSlop) {
                    lua_rawgeti(lua, 2, 1);
                    lua_rawseti(lua, 2, index);
                    lua_pushvalue(lua, row);
                    lua_rawseti(lua, 2, 1);
                    lua_pushboolean(lua, false);
                    return 1;
                }
            }
            lua_settop(lua, bodies);
        }
        lua_settop(lua, cols);
    }
    lua_pushboolean(lua, true);
    return 1;
}
} // namespace

void installContactKernels(lua_State *lua) {
    static const luaL_Reg kernels[] = {
        {"closest", closestLua}, {"find", findSweepLua}, {"prepare", prepareColliderLua},
        {"sweptImpact", sweptImpactLua}, {"refreshEdge", refreshEdgeLua},
        {"projectImpact", projectImpactLua}, {"carryImpact", carryImpactLua}, {"bindSeparateEdge", bindSeparateEdgeLua},
        {"displacePoint", displacePointLua}, {"projectPoint", projectPointLua}, {"pointPass", pointPassLua},
        {"bindProjectDynamic", bindProjectDynamicLua},
        {"dynamicEndpoints", dynamicEndpointsLua},
        {"validTail", validTailLua}, {nullptr, nullptr}
    };
    luaL_newlib(lua, kernels);
    lua_setglobal(lua, "IASPalContactKernels");
}
} // namespace ias::game
