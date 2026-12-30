#include "secondary_extra.hpp"

#include <algorithm>
#include <cmath>

namespace ias::game::secondary {
namespace {

double number(Context &context, Value row, Value key) {
    return context.rawGet(row, key).number();
}

Vec readVector(Context &context, Value row) {
    if (const auto *values = context.inlinePrefix(row, 3))
        return {values[0].number(), values[1].number(), values[2].number()};
    return {number(context, row, 1), number(context, row, 2), number(context, row, 3)};
}

void writeVector(Context &context, Value row, Vec value) {
    context.writeNumericPrefix(row, std::array{value.x, value.y, value.z});
}

Vec direction(Vec value, Vec fallback) {
    const auto squared = value.squared();
    return squared < 1.e-14 ? fallback : value * (1 / std::sqrt(squared));
}

Value firstPresent(Value first, Value second) {
    return first.truth() ? first : second;
}

double tailLength(Context &context, Value node) {
    const auto frame = firstPresent(context.get(node, "animation"), node);
    return context.get(frame, "length").number();
}

void copyPoint(Context &context, Value to, Value from) {
    for (int axis = 1; axis <= 3; ++axis)
        context.set(to, axis, context.rawGet(from, axis));
}

} // namespace

double pushContactEdge(Context &context, Value first, Value second, double t, Vec normal,
                       double depth, bool moveParent) {
    if (depth <= 1.e-7)
        return 0;
    const auto length = tailLength(context, second);
    if (!moveParent) {
        if (t*t < 1.e-12)
            return 0;
        const auto a = readVector(context, first);
        const auto delta = readVector(context, second) - a;
        const auto along = delta.dot(normal);
        Vec tangent = delta - normal * along;
        // Intersect the contact plane with the tip's sphere of reach.
        const auto height = std::min(length, std::max(-length, along + depth/t));
        const auto side = std::sqrt(std::max(0., length*length - height*height));
        const auto squared = tangent.squared();
        if (squared > 1.e-16*length*length) {
            tangent = tangent * (1 / std::sqrt(squared));
        } else if (std::abs(normal.x) < .8) {
            tangent = direction({0, normal.z, -normal.y}, {0, 0, 1});
        } else {
            tangent = direction({-normal.z, 0, normal.x}, {0, 1, 0});
        }
        const auto offset = normal * height + tangent * side;
        writeVector(context, second, a + offset);
        const auto correction = offset - delta;
        return std::max({std::abs(correction.x), std::abs(correction.y), std::abs(correction.z)});
    }

    if (t == 0 || t == 1) {
        const auto point = t == 0 ? first : second;
        const auto correction = std::min(depth, length);
        writeVector(context, point, readVector(context, point) + normal * correction);
        return correction;
    }
    const auto wa = 1 - t;
    const auto scale = std::min(depth/(wa*wa + t*t), length/std::max(wa, t));
    const auto da = wa * scale;
    const auto db = t * scale;
    // Preserve update order when the endpoints share a record.
    writeVector(context, first, readVector(context, first) + normal * da);
    writeVector(context, second, readVector(context, second) + normal * db);
    return std::max(da, db);
}

namespace {

Row pushEdge(Context &context, const Row &args) {
    const auto depth = args[6].number();
    if (depth <= 1.e-7)
        return {0};
    const Vec normal{args[3].number(), args[4].number(), args[5].number()};
    return {pushContactEdge(context, args[0], args[1], args[2].number(), normal, depth, args[7].truth())};
}

struct Clearance {
    double gap;
    Vec normal;
};

Clearance tailParticleGap(Vec a, Vec b, Vec s, double radius) {
    const auto axis = b - a;
    const auto offset = s - a;
    const auto squared = axis.squared();
    const auto t = squared > 1.e-14 ? std::min(1., std::max(0., offset.dot(axis)/squared)) : 0.;
    const auto toParticle = offset - axis * t;
    const auto distance = std::sqrt(toParticle.squared());
    if (distance < 1.e-10)
        return {-radius, {}};
    return {distance - radius, {toParticle.x/distance, toParticle.y/distance, toParticle.z/distance}};
}

bool nearbyParticle(Vec a, Vec b, Vec s, Vec oldA, Vec oldB, Vec oldS, double radius, double pad) {
    const auto axis = [&](double lo, double hi, double p, double q, double t, double old) {
        const auto lower = std::min({lo, hi, p, q}) - radius - pad;
        const auto upper = std::max({lo, hi, p, q}) + radius + pad;
        return !(std::min(t, old) > upper || std::max(t, old) < lower);
    };
    return axis(oldA.x, oldB.x, a.x, b.x, s.x, oldS.x) &&
        axis(oldA.y, oldB.y, a.y, b.y, s.y, oldS.y) &&
        axis(oldA.z, oldB.z, a.z, b.z, s.z, oldS.z);
}

Row validTailParticles(Context &context, const Row &args) {
    const auto [items, over, endpoints] = std::array{args[0], args[1], args[3]};
    const auto pad = args[2].number();
    const auto count = context.length(items);
    for (std::size_t i = 1; i <= count; ++i) {
        const auto row = context.rawGet(items, i);
        const auto newA = context.get(row, "newA");
        const auto newB = context.get(row, "newB");
        const auto target = context.get(row, "target");
        if (context.get(row, "needsFrame").truth()) {
            // Update the shared endpoints before testing the receiver.
            context.invoke(endpoints, {context.get(row, "bar"), over, newA, newB});
        }
        const auto oa = readVector(context, context.get(row, "oldA"));
        const auto ob = readVector(context, context.get(row, "oldB"));
        const auto a = readVector(context, newA);
        const auto b = readVector(context, newB);
        const auto s = readVector(context, target);
        const auto os = readVector(context, context.get(row, "oldTarget"));
        const auto radius = context.get(row, "radius").number();
        if (!nearbyParticle(a, b, s, oa, ob, os, radius, pad))
            continue;

        auto prior = context.get(row, "gap");
        if (!prior.truth()) {
            prior = std::min(pad, tailParticleGap(oa, ob, os, radius).gap);
            context.set(row, "gap", prior);
        }
        const auto old = prior.number();
        const auto [gap, normal] = tailParticleGap(a, b, s, radius);
        if (gap < old - 1.e-7 ||
            std::min((os - oa).dot(normal), (os - ob).dot(normal)) - radius < old - 1.e-7)
            return {false};
    }
    return {true};
}

Value targets(Context &context, Value states, Value sample) {
    const auto garment = context.get(states, "garmentFrames");
    if (garment.truth())
        return garment;
    return firstPresent(context.get(states, "branch"), sample);
}

Vec target(Context &context, Value frames, Value particle) {
    return readVector(context, context.get(frames, context.get(particle, "node")));
}

bool trial(Context &context, Value site, Value b, Value c, Value oldB, Value oldC, Vec goal, double fraction) {
    const auto first = tailLength(context, b);
    const auto second = tailLength(context, c);
    if (first < 1.e-7 || second < 1.e-7)
        return false;
    const auto base = readVector(context, context.get(site, "a"));
    const auto last = readVector(context, oldC);
    Vec axis = last + (goal - last) * fraction - base;
    auto distance = std::sqrt(axis.squared());
    if (distance < 1.e-7)
        return false;
    axis = {axis.x / distance, axis.y / distance, axis.z / distance};
    distance = std::max(1.e-7, std::max(std::abs(first - second), std::min(first + second, distance)));
    const auto height = std::min(first, std::max(-first,
        (first * first - second * second + distance * distance) / (2 * distance)));
    const auto radius = std::sqrt(std::max(0., first * first - height * height));
    Vec tangent = readVector(context, oldB) - base;
    tangent = tangent - axis * tangent.dot(axis);
    auto norm = std::sqrt(tangent.squared());
    if (norm < 1.e-9) {
        tangent = std::abs(axis.x) < .8 ? Vec{0, axis.z, -axis.y} : Vec{-axis.z, 0, axis.x};
        norm = std::sqrt(tangent.squared());
    }
    writeVector(context, b, base + axis * height + tangent * (radius / norm));
    writeVector(context, c, base + axis * distance);
    return true;
}

struct RecoveryKernels {
    Cell *validTail;
    Cell *validParticles;
    Cell *publishOffsetFrames;
    Cell *writeOverrides;
};

Row recoverTails(Context &context, const Row &args, const RecoveryKernels &kernels) {
    const auto [profile, poses, over] = std::array{args[0], args[1], args[2]};
    const auto dt = args[3].number();
    const auto data = context.get(profile, "tails");
    if (!data.truth())
        return {};

    const auto sites = context.get(data, "sites");
    const auto count = context.length(sites);
    bool active = false;
    for (std::size_t i = 1; i <= count; ++i) {
        const auto site = context.rawGet(sites, i);
        const auto states = context.get(site, "states");
        bool attempt = false;
        if (context.get(states, "lastTailContact").truth()) {
            const auto c = context.get(site, "c");
            const auto goal = target(context, targets(context, states, poses), c);
            attempt = (readVector(context, c) - goal).squared() > 1.e-6;
            if (attempt) {
                copyPoint(context, context.get(site, "oldB"), context.get(site, "b"));
                copyPoint(context, context.get(site, "oldC"), c);
                active = true;
            }
        }
        context.set(site, "try", attempt);
    }
    if (!active) {
        context.set(data, "applied", {});
        return {};
    }

    const auto checks = context.get(data, "checks");
    const auto particles = context.get(data, "particles");
    for (std::size_t i = 1, n = context.length(checks); i <= n; ++i) {
        const auto row = context.rawGet(checks, i);
        if (!context.get(row, "bar").truth()) {
            copyPoint(context, context.get(row, "oldA"), context.get(row, "newA"));
            copyPoint(context, context.get(row, "oldB"), context.get(row, "newB"));
        }
        const auto gaps = context.get(row, "gaps");
        const auto bodies = context.get(row, "bodies");
        for (std::size_t j = 1, size = context.length(bodies); j <= size; ++j)
            context.set(gaps, context.rawGet(bodies, j), {});
    }
    for (std::size_t i = 1, n = context.length(particles); i <= n; ++i) {
        const auto row = context.rawGet(particles, i);
        copyPoint(context, context.get(row, "oldTarget"), context.get(row, "target"));
        context.set(row, "gap", {});
    }

    const auto previous = firstPresent(context.get(data, "applied"), 0).number();
    auto fraction = std::min(1., previous + 2.5 * dt);
    bool accepted = false;
    for (int attempt = 0; attempt < 7; ++attempt) {
        for (std::size_t i = 1; i <= count; ++i) {
            const auto site = context.rawGet(sites, i);
            if (!context.get(site, "try").truth())
                continue;

            const auto states = context.get(site, "states");
            const auto frames = targets(context, states, poses);
            const auto b = context.get(site, "b");
            const auto c = context.get(site, "c");
            const auto oldB = context.get(site, "oldB");
            const auto oldC = context.get(site, "oldC");
            const auto goal = target(context, frames, c);
            if (!trial(context, site, b, c, oldB, oldC, goal, fraction * context.get(site, "fade").number())) {
                copyPoint(context, b, oldB);
                copyPoint(context, c, oldC);
            }
            context.invoke(kernels.publishOffsetFrames->value,
                           {context.get(site, "ch"), states, frames, over, context.length(states) - 1, true});
        }
        if (context.invoke(kernels.validTail->value, {profile, checks, over, .01})[0].truth() &&
            context.invoke(kernels.validParticles->value, {particles, over, .01})[0].truth()) {
            accepted = true;
            break;
        }
        fraction *= .5;
    }

    for (std::size_t i = 1; i <= count; ++i) {
        const auto site = context.rawGet(sites, i);
        if (!context.get(site, "try").truth())
            continue;

        const auto b = context.get(site, "b");
        const auto c = context.get(site, "c");
        if (accepted) {
            for (const auto particle : {b, c})
                context.set(particle, "revision", context.get(particle, "revision").number() + 1);
        } else {
            copyPoint(context, b, context.get(site, "oldB"));
            copyPoint(context, c, context.get(site, "oldC"));
        }
        const auto states = context.get(site, "states");
        if (accepted || context.get(states, "groupFrames").truth())
            context.invoke(kernels.writeOverrides->value, {context.get(site, "ch"), states, poses, over});
    }
    context.set(data, "applied", accepted ? fraction : 0);
    if (accepted) {
        const auto moving = context.get(data, "moving");
        for (std::size_t i = 1, n = context.length(moving); i <= n; ++i) {
            const auto item = context.rawGet(moving, i);
            const auto bar = context.get(item, "bar");
            copyPoint(context, context.get(bar, "lastA"), context.get(item, "newA"));
            copyPoint(context, context.get(bar, "lastB"), context.get(item, "newB"));
        }
    }
    return {};
}

Row bindRecovery(Context &context, const Row &args) {
    const RecoveryKernels kernels{context.cell(args[0]), context.cell(args[1]),
                                  context.cell(args[2]), context.cell(args[3])};
    return {context.function([kernels](Context &active, const Row &frame) {
        return recoverTails(active, frame, kernels);
    }, {kernels.validTail, kernels.validParticles, kernels.publishOffsetFrames, kernels.writeOverrides})};
}

} // namespace

void installTailKernels(Context &context) {
    const auto api = context.table();
    context.set(api, "pushEdge", context.function(pushEdge));
    context.set(api, "validTailParticles", context.function(validTailParticles));
    context.set(api, "bindRecovery", context.function(bindRecovery));
    context.setGlobal("IASPalTailKernels", api);
}

} // namespace ias::game::secondary
