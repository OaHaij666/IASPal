#include "secondary_contact.hpp"
#include "secondary_extra.hpp"
#include "secondary_value.hpp"
#include "../solver.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

namespace ias::game::secondary {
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

double number(Context &ctx, Value row, Value field) {
    return ctx.get(row, field).number();
}

Vec vector(Context &ctx, Value row, int first = 1) {
    if (const auto *values = ctx.inlinePrefix(row, first + 2)) {
        const auto *v = values + first - 1;
        return {v[0].number(), v[1].number(), v[2].number()};
    }
    return {ctx.rawGet(row, first).number(), ctx.rawGet(row, first + 1).number(),
            ctx.rawGet(row, first + 2).number()};
}

void writeVector(Context &ctx, Value row, Vec value, int first = 1) {
    if (first == 1) {
        ctx.writeNumericPrefix<3>(row, {value.x, value.y, value.z});
    } else {
        ctx.set(row, first, value.x);
        ctx.set(row, first + 1, value.y);
        ctx.set(row, first + 2, value.z);
    }
}

Vec namedVector(Context &ctx, Value row, const char *x, const char *y, const char *z) {
    return {number(ctx, row, x), number(ctx, row, y), number(ctx, row, z)};
}

void writeVector(Context &ctx, Value row, const char *x, const char *y, const char *z, Vec value) {
    ctx.set(row, x, value.x);
    ctx.set(row, y, value.y);
    ctx.set(row, z, value.z);
}

Value ensureTable(Context &ctx, Value row, Value field) {
    auto entry = ctx.get(row, field);
    if (entry.isNil()) {
        entry = ctx.table();
        ctx.set(row, field, entry);
    }
    return entry;
}

Body readBody(Context &ctx, Value row, bool readCache = true, bool readSphereAxis = false) {
    const auto kind = number(ctx, row, 9);
    const auto axis = kind != 0 || readSphereAxis ? vector(ctx, row, 4) : Vec{};
    const auto cache = readCache ? ctx.rawGet(row, "axis2") : Value{};
    const auto squared = cache.truth() ? cache.number() : kind == 0 ? 0. : axis.squared();
    return {vector(ctx, row), axis, number(ctx, row, 8), kind, squared};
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

Row contactResult(const Contact &hit, bool withGap = false) {
    Row result{hit.clothPosition, hit.bodyPosition, hit.normal.x, hit.normal.y, hit.normal.z};
    if (withGap)
        result.append(hit.gap);
    return result;
}

Row readClosest(Context &ctx, const Row &args) {
    const auto a = vector(ctx, args[0]);
    const bool point = args[0] == args[1];
    return contactResult(closest(a, point ? a : vector(ctx, args[1]), readBody(ctx, args[2]),
                                 args[3].number(), args[4].number(), point), true);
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

Arc readArc(Context &ctx, Value previous, Value poses, Value shape, int bone, int offset) {
    const auto id = ctx.get(shape, bone);
    const auto source = ctx.get(previous, id), target = ctx.get(poses, id);
    Arc arc{vector(ctx, source), vector(ctx, target), vector(ctx, shape, offset),
            vector(ctx, source, 4), vector(ctx, target, 4), number(ctx, source, 7), number(ctx, target, 7)};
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

Bounds readBounds(Context &ctx, Value row) {
    Bounds result;
    if (const auto *values = ctx.inlinePrefix(row, result.size())) {
        for (std::size_t i = 0; i < result.size(); ++i)
            result[i] = values[i].number();
    } else {
        for (std::size_t i = 0; i < result.size(); ++i)
            result[i] = ctx.rawGet(row, i + 1).number();
    }
    return result;
}

void writeBounds(Context &ctx, Value row, const Bounds &bounds) {
    ctx.writeNumericPrefix(row, bounds);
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

Row prepareCollider(Context &ctx, const Row &args) {
    const auto previous = args[0], poses = args[1], shape = args[2], old = args[3], col = args[4];
    const auto kind = number(ctx, col, 9);
    if (kind == 2) {
        ctx.set(col, "bounds", {});
        ctx.set(col, "arcSamples", {});
        ctx.set(col, "sweepPadding", 0);
        return {};
    }
    ctx.set(col, "chordsReady", false);
    const auto start = vector(ctx, col);
    const auto radius = number(ctx, col, 8);
    const auto axis = kind == 0 ? Vec{} : vector(ctx, col, 4);
    ctx.set(col, "axis2", axis.squared());
    const auto box = bodyBounds(start, kind == 1 ? axis : Vec{}, radius + contactSlop, true);
    writeBounds(ctx, ensureTable(ctx, col, "box"), box);
    ctx.set(col, "supportRoundoff", 1.e-12 *
            (std::max(-box[0], box[3]) + std::max(-box[1], box[4]) + std::max(-box[2], box[5])));
    auto bounds = box;
    int steps = 1;
    double pad = 0;
    if (previous.truth()) {
        auto a = readArc(ctx, previous, poses, shape, 1, 3);
        auto b = kind == 1 ? readArc(ctx, previous, poses, shape, 2, 6) : Arc{};
        const auto error = std::max(a.error, b.error);
        const auto tolerance = clamp(radius * .02, 1.e-5, .0005);
        if (error > tolerance)
            steps = static_cast<int>(std::min(std::ceil(std::sqrt(error / tolerance)), 32.));
        pad = error / (steps * steps);
        const auto oldRadius = number(ctx, old, 8);
        const auto oldBox = ctx.get(old, "box");
        Bounds previousBounds;
        if (oldBox.isNil()) {
            const auto oldAxis = number(ctx, old, 9) == 1 ? vector(ctx, old, 4) : Vec{};
            previousBounds = bodyBounds(vector(ctx, old), oldAxis, oldRadius + contactSlop, false);
            writeBounds(ctx, ensureTable(ctx, old, "box"), previousBounds);
        } else {
            previousBounds = readBounds(ctx, oldBox);
        }
        for (int i = 0; i < 3; ++i) {
            bounds[i] = std::min(previousBounds[i], box[i]) - pad;
            bounds[i + 3] = std::max(previousBounds[i + 3], box[i + 3]) + pad;
        }
        if (steps > 1) {
            if (a.halfAngle != 0)
                a.inverseSine = 1 / std::sin(a.halfAngle);
            if (b.halfAngle != 0)
                b.inverseSine = 1 / std::sin(b.halfAngle);
            const auto cache = ensureTable(ctx, col, "arcCache");
            ctx.set(col, "arcSamples", cache);
            for (int i = 1; i < steps; ++i) {
                const auto sample = ensureTable(ctx, cache, i);
                const auto t = static_cast<double>(i) / steps;
                const auto point = a.point(t);
                const auto delta = kind == 1 ? b.point(t) - point : Vec{};
                const auto r = oldRadius + (radius - oldRadius) * t;
                writeVector(ctx, sample, point);
                writeVector(ctx, sample, delta, 4);
                ctx.set(sample, 8, r);
                ctx.set(sample, 9, kind);
                const auto sampleBounds = bodyBounds(point, delta, r + pad + contactSlop, false);
                for (int j = 0; j < 3; ++j) {
                    bounds[j] = std::min(bounds[j], sampleBounds[j]);
                    bounds[j + 3] = std::max(bounds[j + 3], sampleBounds[j + 3]);
                }
            }
            for (auto i = static_cast<int>(ctx.length(cache)); i >= steps; --i)
                ctx.set(cache, i, {});
        }
    }
    if (steps == 1)
        ctx.set(col, "arcSamples", {});
    ctx.set(col, "sweepPadding", pad);
    const auto target = ensureTable(ctx, col, "bounds");
    writeBounds(ctx, target, bounds);
    return {target};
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

const SweepCache &sweepCache(Context &ctx, Value old, Value col, Value samples, std::size_t steps) {
    auto &attachment = ctx.attachment(col);
    const bool created = !attachment;
    if (created)
        attachment = std::make_shared<SweepCache>();
    auto &cache = *static_cast<SweepCache *>(attachment.get());
    if (created || !ctx.get(col, "chordsReady").truth()) {
        cache.start = readBody(ctx, old, true, true);
        const auto end = readBody(ctx, col, false, true);
        auto prior = cache.start;
        for (std::size_t i = 0; i < steps; ++i) {
            const auto next = i + 1 == steps ? end :
                readBody(ctx, ctx.get(samples, static_cast<int>(i + 1)), true, true);
            cache.bodies[i] = next;
            cache.bounds[i] = chordBounds(prior, next);
            prior = next;
        }
        ctx.set(col, "chordsReady", true);
    }
    return cache;
}

std::optional<Contact> findSweep(Context &ctx, Vec a, Vec b, Vec an, Vec bn, Value old, Value col,
                                 double ra, double rb, bool startPoint, bool endPoint, bool terminalNear) {
    const auto bounds = ctx.get(col, "bounds");
    if (bounds.truth() && !terminalNear &&
        !withinSweep(a, b, an, bn, readBounds(ctx, bounds), ra, rb))
        return {};
    if (bounds.truth()) {
        const auto padding = ctx.get(col, "sweepPadding");
        const auto pad = padding.isNil() ? 0 : padding.number();
        ra += pad;
        rb += pad;
    }
    const auto samples = ctx.get(col, "arcSamples");
    if (!bounds.truth() || !samples.truth()) {
        const auto start = readBody(ctx, old, true, true);
        const auto end = readBody(ctx, col, false, true);
        if (!bounds.truth() && !withinSweep(a, b, an, bn, chordBounds(start, end), ra, rb))
            return {};
        return findLinear(a, b, an, bn, start, end, ra, rb, startPoint, endPoint);
    }

    const auto steps = ctx.length(samples) + 1;
    if (steps > 32)
        throw std::invalid_argument("invalid collider sweep subdivision");
    const bool point = startPoint && endPoint && ra == rb;
    const auto &cache = sweepCache(ctx, old, col, samples, steps);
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

Row readSweep(Context &ctx, const Row &args) {
    const bool startPoint = args[0] == args[1], endPoint = args[2] == args[3];
    const auto a = vector(ctx, args[0]), an = vector(ctx, args[2]);
    const auto b = startPoint ? a : vector(ctx, args[1]), bn = endPoint ? an : vector(ctx, args[3]);
    const auto hit = findSweep(ctx, a, b, an, bn, args[4], args[5], args[6].number(), args[7].number(),
                               startPoint, endPoint, args[8].truth());
    return hit ? contactResult(*hit) : Row{};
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

int separatingSide(Context &ctx, Value col, Vec a, Vec b, double ra, double rb) {
    return separatingSide(a, b, readBounds(ctx, ctx.get(col, "box")), ra, rb);
}

double supportPlane(Context &ctx, Value col, const Body &body, Vec normal) {
    auto offset = body.start.dot(normal);
    if (body.kind == 1)
        offset += std::max(0., body.axis.dot(normal));
    return offset + body.radius + number(ctx, col, "worldRoundoff") + contactSlop;
}

bool abovePlane(Vec a, Vec b, double ra, double rb, Vec normal, double plane) {
    return a.dot(normal) > plane + ra && b.dot(normal) > plane + rb;
}

void storeContact(Context &ctx, Value witness, const Contact &contact) {
    ctx.set(witness, "s", contact.clothPosition);
    ctx.set(witness, "u", contact.bodyPosition);
    writeVector(ctx, witness, "x", "y", "z", contact.normal);
}

struct Impact { std::optional<Contact> hit; bool clear = false, queried = false; };

Impact sweptImpact(Context &ctx, Value a0, Value b0, Value a1, Value b1, Value old, Value col,
                    double ra, double rb, Value witness = {}, Value tip = {}) {
    const bool startPoint = a0 == b0, endPoint = a1 == b1;
    const auto an = vector(ctx, a1), bn = endPoint ? an : vector(ctx, b1);
    const auto a = vector(ctx, a0), b = startPoint ? a : vector(ctx, b0);
    const auto body = readBody(ctx, col);
    const auto pad = number(ctx, col, "contactPad");
    const bool edge = !startPoint || ra != rb;

    // Reuse a separating normal when it covers both end poses and the
    // complete rotation padding.
    if (witness.truth() && ctx.get(witness, "sepX").truth()) {
        const auto normal = namedVector(ctx, witness, "sepX", "sepY", "sepZ");
        const auto plane = supportPlane(ctx, col, body, normal);
        ctx.set(witness, "plane", plane);
        if (abovePlane(an, bn, ra, rb, normal, plane + pad) &&
            support(a, b, readBody(ctx, old, false), ra, rb, normal, edge) > pad)
            return {{}, true};
    }
    const auto side = separatingSide(ctx, col, an, bn, ra, rb);
    Contact terminal;
    if (side == 0) {
        terminal = closest(an, bn, body, ra, rb, endPoint);
        if (tip.truth()) {
            ctx.set(tip, "tipRevision", ctx.get(b1, "revision"));
            ctx.set(tip, "tipGap", terminal.gap);
            writeVector(ctx, tip, "tipNX", "tipNY", "tipNZ", terminal.normal);
        }
        if (witness.truth()) {
            ctx.set(witness, "gap", terminal.gap);
            if (terminal.gap > pad) {
                writeVector(ctx, witness, "sepX", "sepY", "sepZ", terminal.normal);
                ctx.set(witness, "plane", supportPlane(ctx, col, body, terminal.normal));
            } else {
                ctx.set(witness, "plane", {});
                ctx.set(witness, "sepX", {});
            }
            if (terminal.gap < 0)
                storeContact(ctx, witness, terminal);
        }
        const auto oldBody = readBody(ctx, old, false);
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
        const auto bounds = readBounds(ctx, ctx.get(col, "bounds"));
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
    auto hit = findSweep(ctx, a, b, an, bn, old, col, ra, rb, startPoint, endPoint, side == 0);
    if (hit && side == 0 && terminal.gap <= 0 && terminal.normal.dot(hit->normal) > .5)
        return {};
    return {hit, false, true};
}

Row readSweptImpact(Context &ctx, const Row &args) {
    const auto impact = sweptImpact(ctx, args[0], args[1], args[2], args[3], args[4], args[5],
                                    args[6].number(), args[7].number(), args[8], args[9]);
    if (impact.clear)
        return {{}, {}, {}, {}, {}, true};
    if (impact.hit)
        return contactResult(*impact.hit);
    return impact.queried ? Row{{}, {}, {}, {}, {}} : Row{};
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

Row refreshEdge(Context &ctx, const Row &args) {
    const auto pair = args[0], a = args[1], b = args[2], col = args[3];
    const auto ra = args[4].number(), rb = args[5].number();
    const auto start = vector(ctx, a), end = vector(ctx, b);
    if (separatingSide(ctx, col, start, end, ra, rb) != 0)
        return {};
    const auto body = readBody(ctx, col);
    const auto hit = closest(start, end, body, ra, rb, a == b);
    ctx.set(pair, "gap", hit.gap);
    if (hit.gap < 0) {
        storeContact(ctx, pair, hit);
    } else {
        writeVector(ctx, pair, "sepX", "sepY", "sepZ", hit.normal);
        ctx.set(pair, "plane", supportPlane(ctx, col, body, hit.normal));
    }
    return {};
}

double projectImpact(Context &ctx, Value a, Value b, const Body &body, const Contact &impact,
                     double ra, double rb, bool moveParent) {
    const auto first = vector(ctx, a), last = vector(ctx, b);
    const auto t = impact.clothPosition;
    const auto d = first + (last - first) * t - body.start - body.axis * impact.bodyPosition;
    const auto n = impact.normal;
    const auto depth = body.radius + ra + t * (rb - ra) - d.x * n.x - d.y * n.y - d.z * n.z;
    return pushContactEdge(ctx, a, b, t, n, depth, moveParent);
}

Row readProjectImpact(Context &ctx, const Row &args) {
    const Contact hit{args[3].number(), args[4].number(), {args[5].number(), args[6].number(), args[7].number()}};
    return {projectImpact(ctx, args[0], args[1], readBody(ctx, args[2], true, true), hit,
                          args[8].number(), args[9].number(), args[10].truth())};
}

double displacePoint(Context &ctx, Value a, Value b, const Body &body, double radius) {
    const auto position = vector(ctx, b);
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
    return pushContactEdge(ctx, a, b, 1, normal, depth, false);
}

Row readDisplacePoint(Context &ctx, const Row &args) {
    return {displacePoint(ctx, args[0], args[1], readBody(ctx, args[2]), args[3].number())};
}

double projectPoint(Context &ctx, Value pair, Value col) {
    const auto a = ctx.get(pair, "a"), b = ctx.get(pair, "b");
    const auto radius = number(ctx, pair, "rB");
    const auto body = readBody(ctx, col, true, true);
    double peak = 0;
    if (ctx.get(col, "inside").truth()) {
        auto offset = vector(ctx, b) - body.start;
        const auto t = clamp(offset.dot(body.axis) * number(ctx, col, 7), 0., 1.);
        offset = offset - body.axis * t;
        const auto length = std::sqrt(offset.squared());
        const auto depth = length - std::max(0., body.radius - radius);
        if (depth > contactSlop)
            peak = pushContactEdge(ctx, a, b, 1,
                                   {-offset.x / length, -offset.y / length, -offset.z / length}, depth, false);
    } else if (body.kind == 2) {
        const auto d = vector(ctx, b) - body.start;
        const auto n = body.axis;
        const auto depth = radius + body.radius - d.x * n.x - d.y * n.y - d.z * n.z;
        peak = pushContactEdge(ctx, a, b, 1, n, depth, false);
    } else {
        const auto point = ctx.get(pair, "pointV");
        if (point.truth()) {
            const auto normal = namedVector(ctx, pair, "px", "py", "pz");
            peak = projectImpact(ctx, a, b, body, {1, point.number(), normal}, radius, radius, false);
        }
        if (peak == 0 && ctx.get(pair, "tipRevision") == ctx.get(b, "revision")) {
            const auto gap = number(ctx, pair, "tipGap");
            if (gap < -contactSlop)
                peak = pushContactEdge(ctx, a, b, 1, namedVector(ctx, pair, "tipNX", "tipNY", "tipNZ"), -gap, false);
        } else {
            const auto correction = displacePoint(ctx, a, b, body, radius);
            if (correction > peak)
                peak = correction;
        }
    }
    return peak;
}

Row readProjectPoint(Context &ctx, const Row &args) {
    return {projectPoint(ctx, args[0], args[1])};
}

Row pointPass(Context &ctx, const Row &args) {
    const auto contacts = args[0];
    const auto start = args[1].number();
    auto first = args[2].number() + 1, dirty = first;
    const auto size = ctx.length(contacts);
    for (std::size_t i = 1; i <= size; ++i) {
        const auto pair = ctx.get(contacts, static_cast<int>(i));
        const auto n = number(ctx, pair, "node");
        if (n >= start) {
            const auto peak = projectPoint(ctx, pair, ctx.get(pair, "body"));
            if (peak > 0) {
                const auto b = ctx.get(pair, "b");
                ctx.set(b, "revision", number(ctx, b, "revision") + 1);
                dirty = std::min(dirty, n);
                if (peak > contactSlop)
                    first = std::min(first, n);
            }
        }
    }
    return {first, dirty};
}

Row carryImpact(Context &ctx, const Row &args) {
    const auto pair = args[0], profile = args[1];
    const auto t = args[2].number(), u = args[3].number();
    const Vec normal{args[4].number(), args[5].number(), args[6].number()};
    const auto a = ctx.get(pair, "a"), b = ctx.get(pair, "b"), c = ctx.get(pair, "body");
    const auto old = ctx.get(ctx.get(profile, "oldCols"), ctx.get(pair, "collider"));
    const auto shift = vector(ctx, c) - vector(ctx, old) + (vector(ctx, c, 4) - vector(ctx, old, 4)) * u;
    const auto travel = shift.dot(normal);
    if (travel > 1.e-8) {
        auto wa = 1 - t;
        const auto a0 = ctx.get(a, "before"), b0 = ctx.get(b, "before");
        const auto actualA = (vector(ctx, a) - vector(ctx, a0)).dot(normal);
        const auto actualB = (vector(ctx, b) - vector(ctx, b0)).dot(normal);
        const auto moveParent = ctx.get(pair, "moveParent").truth();
        const auto velocityA = namedVector(ctx, a, "vx", "vy", "vz");
        const auto velocityB = namedVector(ctx, b, "vx", "vy", "vz");
        const auto velA = moveParent ? velocityA.dot(normal) : actualA;
        const auto velB = velocityB.dot(normal);
        const auto gain = std::min(travel, wa * actualA + t * actualB) - wa * velA - t * velB;
        if (!moveParent)
            wa = 0;
        const auto mass = wa * wa + t * t;
        if (gain > 0 && mass >= 1.e-8) {
            const auto impulse = std::min(gain / mass, travel / std::max(wa, t));
            writeVector(ctx, a, "vx", "vy", "vz", velocityA + normal * (wa * impulse));
            const auto freshB = a == b ? namedVector(ctx, b, "vx", "vy", "vz") : velocityB;
            writeVector(ctx, b, "vx", "vy", "vz", freshB + normal * (t * impulse));
        }
    }
    return {};
}

Vec direction(Vec value, Vec fallback) {
    const auto squared = value.squared();
    return squared < 1.e-14 ? fallback : value * (1 / std::sqrt(squared));
}

double maxComponent(Vec value) {
    return std::max({std::abs(value.x), std::abs(value.y), std::abs(value.z)});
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

Value particleFrame(Context &ctx, Value particle) {
    const auto frame = ctx.get(particle, "animation");
    return frame.truth() ? frame : particle;
}

double separateEdge(Context &ctx, Value ch, Value states, Value pair, bool terminal, Value fit) {
    const auto depth = -number(ctx, pair, "gap");
    if (depth <= contactSlop)
        return 0;
    const auto t = number(ctx, pair, "s");
    const auto normal = namedVector(ctx, pair, "x", "y", "z");
    const auto a = ctx.get(pair, "a"), b = ctx.get(pair, "b");
    const auto moveParent = ctx.get(pair, "moveParent").truth();
    if (!terminal)
        return pushContactEdge(ctx, a, b, t, normal, depth, moveParent);

    const auto c = ctx.get(pair, "body");
    const auto n = number(ctx, pair, "node");
    const auto originalA = vector(ctx, a), originalB = vector(ctx, b);
    Value ancestor;
    const auto fitNode = [&](double node, Vec axis) {
        ctx.invoke(fit, {ch, states, node, axis.x, axis.y, axis.z});
    };
    if (moveParent) {
        ancestor = ctx.get(states, n - 2);
        const auto frame = particleFrame(ctx, a);
        const auto length = number(ctx, frame, "length");
        const auto parent = vector(ctx, ancestor);
        const auto wa = 1 - t;
        const auto turn = (originalA - parent).dot(normal) / std::max(1.e-8, length);
        const auto mass = wa * wa + t * t;
        const auto movable = mass - wa * wa * std::min(1., turn * turn);
        pushContactEdge(ctx, a, b, t, normal, depth * std::min(2., mass / std::max(1.e-8, movable)), true);
        const auto fallback = namedVector(ctx, frame, "ux", "uy", "uz");
        writeVector(ctx, a, parent + direction(vector(ctx, a) - parent, fallback) * length);
        fitNode(n - 1, normal);
    }
    const auto body = readBody(ctx, c);
    const auto ra = number(ctx, pair, "rA"), r = body.radius + ra;
    auto parent = vector(ctx, a);
    auto plane = tangentPlane(parent, body, r, normal);
    if (!plane && moveParent) {
        const auto hit = closest(parent, parent, body, ra, ra, true);
        if (hit.gap < 0) {
            pushContactEdge(ctx, ancestor, a, 1, hit.normal, -hit.gap + 1.e-9, false);
            parent = vector(ctx, a);
            plane = tangentPlane(parent, body, r, normal);
        }
    }
    if (plane) {
        const auto frame = particleFrame(ctx, b);
        const auto fallback = namedVector(ctx, frame, "ux", "uy", "uz");
        const auto delta = direction(vector(ctx, b) - parent, fallback) * number(ctx, frame, "length");
        writeVector(ctx, b, parent + delta);
        const auto shift = body.radius + number(ctx, pair, "rB") - plane->distance - delta.dot(plane->normal);
        if (shift > 0)
            pushContactEdge(ctx, a, b, 1, plane->normal, shift, false);
        fitNode(n, plane->normal);
    } else if (!moveParent) {
        return pushContactEdge(ctx, a, b, t, normal, depth, false);
    }
    return std::max(maxComponent(vector(ctx, a) - originalA), maxComponent(vector(ctx, b) - originalB));
}

Row bindSeparateEdge(Context &ctx, const Row &args) {
    const auto fit = ctx.cell(args[0]);
    return {ctx.function([fit](Context &context, const Row &input) -> Row {
        return {separateEdge(context, input[0], input[1], input[2], input[3].truth(), fit->value)};
    }, {fit})};
}

Vec rotateOffset(Context &ctx, Value overrides, Value shape, int bone, int offset) {
    const auto pose = ctx.get(overrides, ctx.get(shape, bone));
    const auto q = vector(ctx, pose, 4);
    const auto w = number(ctx, pose, 7);
    const auto v = vector(ctx, shape, offset);
    const auto cross = q.cross(v) * 2;
    // Keep the addition order stable at contact thresholds.
    return {v.x + w * cross.x + q.y * cross.z - q.z * cross.y,
            v.y + w * cross.y + q.z * cross.x - q.x * cross.z,
            v.z + w * cross.z + q.x * cross.y - q.y * cross.x};
}

std::pair<Vec, Vec> dynamicEndpoints(Context &ctx, Value bar, Value overrides) {
    const auto shape = ctx.get(bar, "shape");
    const auto ownerA = ctx.get(bar, "ownerA"), ownerB = ctx.get(bar, "ownerB");
    const auto kind = number(ctx, shape, 10);
    auto a = vector(ctx, ownerA);
    Vec b;
    if (ctx.get(bar, "atJoints").truth()) {
        b = kind == 0 ? a : vector(ctx, ownerB);
    } else {
        if (ctx.get(bar, "offsetA").truth())
            a = a + rotateOffset(ctx, overrides, shape, 1, 3);
        if (kind == 0) {
            b = a;
        } else if (kind == 1) {
            b = vector(ctx, ownerB);
            if (ctx.get(bar, "rotateB").truth())
                b = b + rotateOffset(ctx, overrides, shape, 2, 6);
        } else {
            b = rotateOffset(ctx, overrides, shape, 1, 6);
        }
    }
    return {a, b};
}

Row readDynamicEndpoints(Context &ctx, const Row &args) {
    const auto [a, b] = dynamicEndpoints(ctx, args[0], args[1]);
    writeVector(ctx, args[2], a);
    writeVector(ctx, args[3], b);
    return {};
}

bool overlaps(const Bounds &box, Vec lo, Vec hi) {
    return !(lo.x > box[3] || hi.x < box[0] || lo.y > box[4] || hi.y < box[1] ||
             lo.z > box[5] || hi.z < box[2]);
}

struct DynamicCallbacks {
    Value pushDynamic, pushBody, particles, translate;
};

double callPush(Context &ctx, Value callback, Value bar, Value col, double t, Vec normal, double depth) {
    const auto result = col.truth() ? ctx.invoke(callback, {bar, col, t, normal.x, normal.y, normal.z, depth}) :
                                      ctx.invoke(callback, {bar, t, normal.x, normal.y, normal.z, depth});
    return result[0].number();
}

double dynamicBody(Context &ctx, Value bar, Value col, Value old, bool sweep, Value witness,
                   const DynamicCallbacks &callbacks) {
    const auto a = ctx.get(bar, "a"), b = ctx.get(bar, "b");
    const auto shape = ctx.get(bar, "shape");
    const auto r = number(ctx, shape, 9);
    const auto body = readBody(ctx, col, true, true);
    if (body.kind == 2 || ctx.get(col, "inside").truth()) {
        // Read each endpoint after applying the previous correction. A
        // one-owner primitive moves both of them with the same joint.
        double worst = 0;
        const auto last = number(ctx, shape, 10) == 0 ? 0 : 1;
        for (int i = 0; i <= last; ++i) {
            const auto point = vector(ctx, i == 0 ? a : b);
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
                worst = std::max(worst, callPush(ctx, callbacks.pushDynamic, bar, {}, i, normal, depth));
        }
        return worst;
    }

    const auto lastA = ctx.get(bar, "lastA");
    if (sweep && ctx.get(lastA, 1).truth() && ctx.get(old, 1).truth()) {
        ctx.set(witness, "gap", {});
        if (ctx.get(bar, "relax").truth())
            ctx.set(witness, "contactCycle", ctx.get(ctx.get(bar, "p"), "dynamicCycle"));
        const auto lastB = ctx.get(bar, "lastB");
        const auto impact = sweptImpact(ctx, lastA, lastB, a, b, old, col, r, r, witness);
        if (impact.clear)
            return 0;
        if (impact.hit) {
            const auto start = vector(ctx, a), end = vector(ctx, b);
            const auto &hit = *impact.hit;
            const auto n = hit.normal;
            const auto d = start + (end - start) * hit.clothPosition - body.start - body.axis * hit.bodyPosition;
            const auto depth = r + body.radius - d.x * n.x - d.y * n.y - d.z * n.z;
            const auto applied = callPush(ctx, callbacks.pushBody, bar, col, hit.clothPosition, n, depth);
            if (applied > 0)
                return applied;
        } else if (const auto gap = ctx.get(witness, "gap"); gap.truth()) {
            if (gap.number() < 0)
                return callPush(ctx, callbacks.pushBody, bar, col, number(ctx, witness, "s"),
                                namedVector(ctx, witness, "x", "y", "z"), -gap.number());
            return 0;
        }
    } else if (ctx.get(witness, "sepX").truth()) {
        const auto normal = namedVector(ctx, witness, "sepX", "sepY", "sepZ");
        if (support(vector(ctx, a), vector(ctx, b), body, r, r, normal, a != b) >
            number(ctx, col, "worldRoundoff") + contactSlop)
            return 0;
    }

    const auto start = vector(ctx, a), end = vector(ctx, b);
    if (separatingSide(ctx, col, start, end, r, r) != 0)
        return 0;
    const auto hit = closest(start, end, body, r, r, a == b);
    if (hit.gap > number(ctx, col, "contactPad"))
        writeVector(ctx, witness, "sepX", "sepY", "sepZ", hit.normal);
    if (hit.gap >= 0)
        return 0;
    auto depth = -hit.gap;
    if (ctx.get(bar, "relax").truth()) {
        const auto profile = ctx.get(bar, "p");
        if (ctx.get(profile, "fastBody").truth() && ctx.get(profile, "groupPass") == 2 &&
            depth > 1.e-6 && depth < .001 &&
            ctx.get(witness, "contactCycle") == ctx.get(profile, "dynamicCycle")) {
            const auto previousGap = ctx.get(witness, "gap");
            if (previousGap.truth() && depth < -previousGap.number() * .75 &&
                hit.normal.dot(namedVector(ctx, witness, "x", "y", "z")) > .9999 &&
                std::abs(hit.clothPosition - number(ctx, witness, "s")) < .01)
                depth += std::min({.00025, depth, depth * depth / (-previousGap.number() - depth)});
        }
    }
    return callPush(ctx, callbacks.pushBody, bar, col, hit.clothPosition, hit.normal, depth);
}

bool contains(const Bounds &box, Vec point) {
    return point.x >= box[0] && point.x <= box[3] && point.y >= box[1] && point.y <= box[4] &&
           point.z >= box[2] && point.z <= box[5];
}

Value ownerVersion(Context &ctx, Value owner) {
    return ctx.get(ctx.get(owner, "dynamicChain"), "dynamicVersion");
}

Bounds sweptBarBounds(Vec a, Vec b) {
    return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z),
            std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)};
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

int sequenceLength(Context &ctx, Value row) {
    return static_cast<int>(ctx.length(row));
}

void trim(Context &ctx, Value row, int count) {
    const auto size = sequenceLength(ctx, row);
    for (auto i = count + 1; i <= size; ++i)
        ctx.set(row, i, {});
}

void updateDynamicPoint(Context &ctx, Value point) {
    const auto watchers = ctx.get(point, "watch");
    if (!watchers.truth())
        return;
    const auto xyz = vector(ctx, point);
    const auto pastX = ctx.get(point, "bx");
    if (pastX.truth() && !(std::abs(xyz.x - pastX.number()) > .015 ||
        std::abs(xyz.y - number(ctx, point, "by")) > .015 ||
        std::abs(xyz.z - number(ctx, point, "bz")) > .015))
        return;
    writeVector(ctx, point, "bx", "by", "bz", xyz);
    const auto length = sequenceLength(ctx, watchers);
    for (int i = 1; i <= length; ++i) {
        const auto bar = ctx.get(watchers, i);
        const auto box = ctx.get(bar, "bounds");
        if (ctx.get(box, 1).truth() && !ctx.get(bar, "stale").truth()) {
            const auto included = ctx.get(bar, "included");
            if (ctx.get(bar, "setVersion") != ctx.get(included, point)) {
                const auto shape = ctx.get(bar, "shape");
                const auto margin = .015 + number(ctx, point, "r") + number(ctx, shape, 9);
                auto padded = readBounds(ctx, box);
                extendBounds(padded, margin);
                if (contains(padded, xyz))
                    ctx.set(bar, "stale", true);
            }
        }
    }
}

void dynamicNear(Context &ctx, Value bar, Value profile, bool sweep) {
    const auto a = vector(ctx, ctx.get(bar, "a")), b = vector(ctx, ctx.get(bar, "b"));
    const auto box = ctx.get(bar, "bounds");
    const bool haveBox = ctx.get(box, 1).truth();
    auto fat = haveBox ? readBounds(ctx, box) : Bounds{};
    const bool stale = ctx.get(bar, "stale").truth();
    const auto generation = ctx.get(profile, "generation");
    const bool sameGeneration = ctx.get(bar, "bodyGeneration") == generation;
    if (!sweep && !stale && sameGeneration && haveBox && contains(fat, a) && contains(fat, b))
        return;

    auto swept = sweptBarBounds(a, b);
    if (sweep) {
        const auto previousA = ctx.get(bar, "lastA");
        if (ctx.get(previousA, 1).truth()) {
            includePoint(swept, vector(ctx, previousA));
            includePoint(swept, vector(ctx, ctx.get(bar, "lastB")));
        }
    }
    const bool rebuild = !haveBox || !contains(fat, {swept[0], swept[1], swept[2]}) ||
                        !contains(fat, {swept[3], swept[4], swept[5]});
    if (!rebuild && !stale && sameGeneration)
        return;
    if (rebuild) {
        fat = swept;
        extendBounds(fat, .012);
        writeBounds(ctx, box, fat);
    }
    extendBounds(fat, number(ctx, ctx.get(bar, "shape"), 9));
    if (!ctx.get(bar, "scanHits").truth() && (rebuild || stale)) {
        ctx.set(bar, "stale", {});
        const auto version = number(ctx, bar, "setVersion") + 1;
        ctx.set(bar, "setVersion", version);
        const auto near = ctx.get(bar, "nearby"), hits = ctx.get(bar, "hits"), included = ctx.get(bar, "included");
        const auto length = sequenceLength(ctx, hits);
        int count = 0;
        for (int i = 1; i <= length; ++i) {
            const auto point = ctx.get(hits, i);
            const auto state = ctx.get(point, "state");
            auto bounds = fat;
            extendBounds(bounds, number(ctx, point, "radius") + .015);
            if (contains(bounds, namedVector(ctx, state, "bx", "by", "bz"))) {
                ctx.set(near, ++count, i);
                ctx.set(included, state, version);
            }
        }
        trim(ctx, near, count);
    }
    if (ctx.get(bar, "scanBodies").truth()) {
        ctx.set(bar, "bodyGeneration", generation);
    } else if (rebuild || !sameGeneration) {
        ctx.set(bar, "bodyGeneration", generation);
        const auto near = ctx.get(bar, "nearBodies"), bodies = ctx.get(bar, "bodies");
        const auto allBounds = ctx.get(profile, "fat");
        const auto length = sequenceLength(ctx, bodies);
        int count = 0;
        for (int i = 1; i <= length; ++i) {
            const auto bound = ctx.get(allBounds, ctx.get(bodies, i));
            if (!ctx.get(bound, 1).truth() ||
                overlaps(readBounds(ctx, bound), {fat[0], fat[1], fat[2]}, {fat[3], fat[4], fat[5]}))
                ctx.set(near, ++count, i);
        }
        trim(ctx, near, count);
    }
}

void bodyNeighbours(Context &ctx, Value bar, Value profile, bool sweep, Value cycle, Vec a, Vec b, Value bodies) {
    const auto box = ctx.get(bar, "bodyBox"), lastA = ctx.get(bar, "lastA");
    const auto previous = sweep ? ctx.get(lastA, 1) : Value{false};
    const bool hasPrevious = previous.truth();
    if (ctx.get(bar, "boxCycle") == cycle && (!hasPrevious || ctx.get(bar, "forSweep") == previous)) {
        const auto fat = readBounds(ctx, box);
        if (contains(fat, a) && contains(fat, b))
            return;
    }
    auto swept = sweptBarBounds(a, b);
    if (hasPrevious) {
        includePoint(swept, vector(ctx, lastA));
        includePoint(swept, vector(ctx, ctx.get(bar, "lastB")));
    }
    extendBounds(swept, .004);
    writeBounds(ctx, box, swept);
    ctx.set(bar, "boxCycle", cycle);
    ctx.set(bar, "forSweep", previous);
    extendBounds(swept, number(ctx, ctx.get(bar, "shape"), 9) + contactSlop);
    const auto mask = ctx.get(bar, "bodyMask");
    const auto terminal = ctx.get(mask, "terminal"), full = ctx.get(mask, "swept");
    const auto length = sequenceLength(ctx, bodies);
    if (ctx.get(mask, "cycle") != cycle) {
        const auto cols = ctx.get(profile, "cols");
        for (int i = 1; i <= length; ++i) {
            const auto col = ctx.get(cols, ctx.get(bodies, i));
            ctx.set(terminal, i, ctx.get(col, "box"));
            ctx.set(full, i, ctx.get(col, "bounds"));
        }
        ctx.set(mask, "cycle", cycle);
    }
    const auto localBodies = ctx.get(bar, "localBodies");
    int count = 0;
    for (int i = 1; i <= length; ++i) {
        const auto bound = ctx.get(hasPrevious ? full : terminal, i);
        if (!bound.truth() ||
            overlaps(readBounds(ctx, bound), {swept[0], swept[1], swept[2]}, {swept[3], swept[4], swept[5]}))
            ctx.set(localBodies, ++count, i);
    }
    ctx.set(bar, "localCount", count);
}

double projectBodyEntry(Context &ctx, Value bar, Value bodies, int index, Value cols, Value oldCols,
                        bool sweep, const DynamicCallbacks &callbacks) {
    const auto id = ctx.get(bodies, index);
    const auto col = ctx.get(cols, id), old = ctx.get(oldCols, id);
    const auto witness = ctx.get(ctx.get(bar, "witnesses"), id);
    return dynamicBody(ctx, bar, col, old, sweep, witness, callbacks);
}

bool ownersMatch(Context &ctx, Value bar, Value a, Value b, const char *revA, const char *revB) {
    return ctx.get(bar, revA) == ctx.get(a, "revision") && ctx.get(bar, revB) == ctx.get(b, "revision") &&
        (!ctx.get(bar, "rotateA").truth() || ctx.get(bar, "frameA") == ownerVersion(ctx, a)) &&
        (!ctx.get(bar, "rotateB").truth() || ctx.get(bar, "frameB") == ownerVersion(ctx, b));
}

void storeOwnerState(Context &ctx, Value bar, Value a, Value b, const char *revA, const char *revB) {
    ctx.set(bar, revA, ctx.get(a, "revision"));
    ctx.set(bar, revB, ctx.get(b, "revision"));
    ctx.set(bar, "frameA", ownerVersion(ctx, a));
    ctx.set(bar, "frameB", ownerVersion(ctx, b));
}

double projectBodyOnly(Context &ctx, Value profile, Value over, bool sweep, const DynamicCallbacks &callbacks) {
    const auto cycle = ctx.get(profile, "dynamicCycle");
    const auto bars = ctx.get(profile, "activeDynamic");
    const auto cols = ctx.get(profile, "cols"), oldCols = ctx.get(profile, "oldCols");
    double residual = 0;
    const auto length = sequenceLength(ctx, bars);
    for (int n = 1; n <= length; ++n) {
        const auto bar = ctx.get(bars, n);
        const auto ownerA = ctx.get(bar, "ownerA"), ownerB = ctx.get(bar, "ownerB");
        if (ctx.get(bar, "cleanCycle") == cycle && ownersMatch(ctx, bar, ownerA, ownerB, "revA", "revB"))
            continue;

        const auto pointA = ctx.get(bar, "a"), pointB = ctx.get(bar, "b");
        const auto [a, b] = dynamicEndpoints(ctx, bar, over);
        writeVector(ctx, pointA, a);
        writeVector(ctx, pointB, b);
        if (ctx.get(bar, "paired").truth())
            ctx.set(bar, "lastT", {});
        const auto bodies = ctx.get(bar, "bodies");
        bodyNeighbours(ctx, bar, profile, sweep, cycle, a, b, bodies);
        const auto box = readBounds(ctx, ctx.get(bar, "bodyBox"));
        const auto localBodies = ctx.get(bar, "localBodies");
        const auto count = static_cast<int>(number(ctx, bar, "localCount"));
        bool moved = false;
        for (int cursor = 1; cursor <= count; ++cursor) {
            const auto index = static_cast<int>(number(ctx, localBodies, cursor));
            const auto push = projectBodyEntry(ctx, bar, bodies, index, cols, oldCols, sweep, callbacks);
            if (push > 0) {
                moved = true;
                residual = std::max(residual, push);
                if (!contains(box, vector(ctx, pointA)) || !contains(box, vector(ctx, pointB))) {
                    const auto limit = sequenceLength(ctx, bodies);
                    for (auto j = index + 1; j <= limit; ++j)
                        residual = std::max(residual, projectBodyEntry(ctx, bar, bodies, j, cols, oldCols, sweep, callbacks));
                    break;
                }
            }
        }
        if (moved) {
            ctx.set(bar, "cleanCycle", {});
        } else {
            ctx.set(bar, "cleanCycle", cycle);
            storeOwnerState(ctx, bar, ownerA, ownerB, "revA", "revB");
        }
    }
    return residual;
}

bool unchangedBar(Context &ctx, Value bar, Value cycle, Value a, Value b, Value hits) {
    if (ctx.get(bar, "cycle") != cycle || ctx.get(bar, "stale").truth() ||
        !ownersMatch(ctx, bar, a, b, "seenA", "seenB"))
        return false;
    const auto nearby = ctx.get(bar, "nearby"), observed = ctx.get(bar, "observed");
    const auto length = sequenceLength(ctx, nearby);
    for (int i = 1; i <= length; ++i) {
        const auto id = ctx.get(nearby, i);
        const auto state = ctx.get(ctx.get(hits, id), "state");
        if (ctx.get(state, "revision") != ctx.get(observed, id))
            return false;
    }
    return true;
}

void observeBar(Context &ctx, Value bar, Value cycle, Value a, Value b, Value hits) {
    ctx.set(bar, "cycle", cycle);
    storeOwnerState(ctx, bar, a, b, "seenA", "seenB");
    const auto nearby = ctx.get(bar, "nearby"), observed = ctx.get(bar, "observed");
    const auto length = sequenceLength(ctx, nearby);
    for (int i = 1; i <= length; ++i) {
        const auto id = ctx.get(nearby, i);
        const auto state = ctx.get(ctx.get(hits, id), "state");
        ctx.set(observed, id, ctx.get(state, "revision"));
    }
}

double fitReachableBar(Context &ctx, Value bar, Value a, Value b, Value translate) {
    const auto profile = ctx.get(bar, "p");
    double residual = 0;
    for (const auto node : {a, b}) {
        const auto index = number(ctx, node, "dynamicIndex");
        if (index > 1) {
            const auto chain = ctx.get(node, "dynamicChain");
            const auto parent = ctx.get(chain, index - 1);
            const auto frame = particleFrame(ctx, node);
            const auto offset = vector(ctx, node) - vector(ctx, parent);
            const auto length = std::sqrt(offset.squared());
            const auto delta = number(ctx, frame, "length") - length;
            if (length > contactSlop && std::abs(delta) > contactSlop) {
                const auto correction = offset * (delta / length);
                ctx.invoke(translate, {node, correction.x, correction.y, correction.z, profile});
                residual = std::max(residual, std::abs(delta));
            }
        }
    }
    return residual;
}

double projectDynamic(Context &ctx, Value profile, Value over, bool sweep, const DynamicCallbacks &callbacks) {
    if (ctx.get(profile, "fastBody").truth())
        return projectBodyOnly(ctx, profile, over, sweep, callbacks);
    if (ctx.get(profile, "dynamic").truth()) {
        const auto watch = ctx.get(profile, "dynamicWatch");
        const auto length = sequenceLength(ctx, watch);
        for (int i = 1; i <= length; ++i)
            updateDynamicPoint(ctx, ctx.get(watch, i));
    }
    double residual = 0;
    const auto bars = ctx.get(profile, "activeDynamic"), cycle = ctx.get(profile, "dynamicCycle");
    const auto cols = ctx.get(profile, "cols"), oldCols = ctx.get(profile, "oldCols");
    const auto count = sequenceLength(ctx, bars);
    const bool dynamicOnly = ctx.get(profile, "dynamicOnly").truth();
    for (int i = 1; i <= count; ++i) {
        const auto bar = ctx.get(bars, i);
        const auto ownerA = ctx.get(bar, "ownerA"), ownerB = ctx.get(bar, "ownerB");
        const auto hits = ctx.get(bar, "hits");
        if (dynamicOnly && unchangedBar(ctx, bar, cycle, ownerA, ownerB, hits))
            continue;

        const bool paired = ctx.get(bar, "paired").truth();
        if (paired && !ctx.get(ctx.get(bar, "p"), "dynamicOnly").truth() && !sweep)
            residual = std::max(residual, fitReachableBar(ctx, bar, ownerA, ownerB, callbacks.translate));
        const auto [a, b] = dynamicEndpoints(ctx, bar, over);
        writeVector(ctx, ctx.get(bar, "a"), a);
        writeVector(ctx, ctx.get(bar, "b"), b);
        if (!ctx.get(bar, "scan").truth())
            dynamicNear(ctx, bar, profile, sweep);
        double peak = sequenceLength(ctx, hits) > 0 ? ctx.invoke(callbacks.particles, {bar})[0].number() : 0;
        const auto bodies = ctx.get(bar, "bodies");
        const auto length = sequenceLength(ctx, bodies);
        if (length > 0 && !(ctx.get(ownerA, "pinned").truth() && ctx.get(ownerB, "pinned").truth())) {
            if (paired)
                ctx.set(bar, "lastT", {});
            bool scan = ctx.get(bar, "scanBodies").truth();
            if (!scan && peak > 0)
                dynamicNear(ctx, bar, profile, sweep);
            const auto near = ctx.get(bar, "nearBodies");
            const auto nearby = sequenceLength(ctx, near);
            int cursor = 1, last = 0;
            while (scan ? last < length : cursor <= nearby) {
                const auto index = scan ? last + 1 : static_cast<int>(number(ctx, near, cursor));
                if (index > length)
                    break;
                last = index;
                ++cursor;
                const auto moved = projectBodyEntry(ctx, bar, bodies, index, cols, oldCols, sweep, callbacks);
                if (moved > 0) {
                    scan = true;
                    peak = std::max(peak, moved);
                }
            }
        }
        residual = std::max(residual, peak);
        if (dynamicOnly) {
            if (peak > 0)
                ctx.set(bar, "cycle", {});
            else
                observeBar(ctx, bar, cycle, ownerA, ownerB, hits);
        }
    }
    return residual;
}

Row bindProjectDynamic(Context &ctx, const Row &args) {
    const auto push = ctx.cell(args[0]), pushBody = ctx.cell(args[1]);
    const auto particles = ctx.cell(args[2]), translate = ctx.cell(args[3]);
    return {ctx.function([push, pushBody, particles, translate](Context &context, const Row &input) -> Row {
        const DynamicCallbacks callbacks{push->value, pushBody->value, particles->value, translate->value};
        return {projectDynamic(context, input[0], input[1], input[2].truth(), callbacks)};
    }, {push, pushBody, particles, translate})};
}

Row validTail(Context &ctx, const Row &args) {
    const auto items = args[1];
    const auto pad = args[3].number();
    const auto cols = ctx.get(args[0], "cols");
    const auto count = ctx.length(items);
    for (std::size_t index = 1; index <= count; ++index) {
        const auto row = ctx.get(items, static_cast<int>(index));
        const auto newA = ctx.get(row, "newA"), newB = ctx.get(row, "newB");
        const auto bar = ctx.get(row, "bar");
        Vec a, b;
        if (bar.truth()) {
            const auto endpoints = dynamicEndpoints(ctx, bar, args[2]);
            a = endpoints.first;
            b = endpoints.second;
            writeVector(ctx, newA, a);
            writeVector(ctx, newB, b);
        } else {
            a = vector(ctx, newA);
            b = vector(ctx, newB);
        }
        const auto oldA = ctx.get(row, "oldA"), oldB = ctx.get(row, "oldB");
        const auto oa = vector(ctx, oldA), ob = vector(ctx, oldB);
        const auto ra = number(ctx, row, "ra"), rb = number(ctx, row, "rb");
        const auto r = std::max(ra, rb) + pad;
        const Vec lo{std::min({oa.x, ob.x, a.x, b.x}) - r, std::min({oa.y, ob.y, a.y, b.y}) - r,
                     std::min({oa.z, ob.z, a.z, b.z}) - r};
        const Vec hi{std::max({oa.x, ob.x, a.x, b.x}) + r, std::max({oa.y, ob.y, a.y, b.y}) + r,
                     std::max({oa.z, ob.z, a.z, b.z}) + r};
        const auto gaps = ctx.get(row, "gaps"), bodies = ctx.get(row, "bodies");
        const auto bodyCount = ctx.length(bodies);
        for (std::size_t i = 1; i <= bodyCount; ++i) {
            const auto id = ctx.get(bodies, static_cast<int>(i));
            const auto col = ctx.get(cols, id);
            if (!overlaps(readBounds(ctx, ctx.get(col, "box")), lo, hi))
                continue;
            const auto body = readBody(ctx, col);
            const bool oldPoint = oldA == oldB;
            const auto cached = ctx.get(gaps, id);
            double gap;
            if (cached.truth()) {
                gap = cached.number();
            } else {
                gap = std::min(pad, closest(oa, ob, body, ra, rb, oldPoint).gap);
                ctx.set(gaps, id, gap);
            }
            const auto hit = closest(a, b, body, ra, rb, newA == newB);
            if (hit.gap < gap - contactSlop ||
                support(oa, ob, body, ra, rb, hit.normal, !oldPoint || ra != rb) < gap - contactSlop) {
                ctx.set(items, static_cast<int>(index), ctx.get(items, 1));
                ctx.set(items, 1, row);
                return {false};
            }
        }
    }
    return {true};
}
} // namespace

void installContactKernels(Context &ctx) {
    using Kernel = Row (*)(Context &, const Row &);
    const std::pair<const char *, Kernel> functions[] = {
        {"closest", readClosest}, {"prepare", prepareCollider}, {"find", readSweep},
        {"sweptImpact", readSweptImpact}, {"refreshEdge", refreshEdge}, {"projectImpact", readProjectImpact},
        {"displacePoint", readDisplacePoint}, {"projectPoint", readProjectPoint}, {"pointPass", pointPass},
        {"carryImpact", carryImpact}, {"bindSeparateEdge", bindSeparateEdge},
        {"bindProjectDynamic", bindProjectDynamic}, {"dynamicEndpoints", readDynamicEndpoints}, {"validTail", validTail}
    };
    const auto kernels = ctx.table();
    for (const auto &[name, function] : functions)
        ctx.set(kernels, name, ctx.function(function));
    ctx.setGlobal("IASPalContactKernels", kernels);
}
} // namespace ias::game::secondary
