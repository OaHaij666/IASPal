#include "secondary_frame.hpp"
#include "secondary_value.hpp"

#include "../solver.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <stdexcept>
#include <utility>

namespace ias::game::secondary {
namespace {

constexpr double clockTolerance = 1.e-7;

} // namespace

LiveClock liveClock(double remainder, double dt, double fixed) {
    const auto ticks = dt / fixed;
    const auto budget = remainder + ticks;
    const auto steps = std::max(1., std::floor(budget + clockTolerance));
    const auto ratio = std::max(.001, ticks / steps);
    return {steps, std::max(0., budget - steps), std::abs(ratio - 1) < clockTolerance ? 0. : ratio};
}

ContactClock contactClock(double carry, double dt, double fixed, bool guarded, bool priorNear) {
    const auto time = carry + dt;
    auto steps = std::max(0., std::floor(time / fixed + clockTolerance));
    const auto nearTick = std::abs(dt - fixed) <= fixed * .125;
    // The next frame pays back a tick borrowed near the authored rate.
    const auto borrowed = steps == 0 && !guarded && nearTick && priorNear && time >= fixed * .875;
    if (borrowed)
        steps = 1;
    return {steps, time - steps * fixed, nearTick, borrowed};
}

namespace {

double stepCount(double steps) {
    if (!std::isfinite(steps) || steps < -0x1p63 || steps >= 0x1p63)
        throw std::runtime_error("IAS step count is out of range");
    return steps;
}

Value firstFraction(double steps, double carry, double dt, double fixed, bool borrowed) {
    if (steps <= 0)
        return {};
    const auto phase = (fixed - carry) / dt;
    return borrowed ? phase : std::min(1., phase);
}

Row liveStep(Context &, const Row &in) {
    const auto clock = liveClock(in[0].number(), in[1].number(), in[2].number());
    return {stepCount(clock.steps), clock.remainder, clock.ratio == 0 ? Value{} : Value(clock.ratio)};
}

Row contactStep(Context &, const Row &in) {
    const auto carry = in[0].number();
    const auto dt = in[1].number();
    const auto fixed = in[2].number();
    const auto clock = contactClock(carry, dt, fixed, in[3].truth(), in[4].truth());
    return {stepCount(clock.steps), clock.remainder, clock.nearTick,
            firstFraction(clock.steps, carry, dt, fixed, clock.borrowed)};
}

Row ordinaryStep(Context &, const Row &in) {
    const auto carry = in[0].number();
    const auto dt = in[1].number();
    const auto fixed = in[2].number();
    const auto time = carry + dt;
    const auto steps = std::floor(time / fixed + clockTolerance);
    return {stepCount(steps), std::max(0., time - steps * fixed), firstFraction(steps, carry, dt, fixed, false)};
}

template <typename Read>
void blendRotation(Read read, double phase, std::array<double, 7> &result) {
    std::array<double, 4> q, r;
    for (int i = 0; i < 4; ++i) {
        const auto [a, b] = read(i + 3);
        q[i] = a;
        r[i] = b;
    }
    const auto flip = q[0] * r[0] + q[1] * r[1] + q[2] * r[2] + q[3] * r[3] < 0;
    for (int i = 0; i < 4; ++i) {
        const auto end = flip ? -r[i] : r[i];
        q[i] += phase * (end - q[i]);
    }
    const auto inverse = 1 / std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    for (int i = 0; i < 4; ++i)
        result[i + 3] = q[i] * inverse;
}

template <typename Read>
void blendRows(Context &ctx, Value out, Read read, bool rotates, double phase) {
    // Read the entire result before writing over either endpoint.
    if (!rotates) {
        std::array<double, 3> position;
        for (int i = 0; i < 3; ++i) {
            const auto [start, end] = read(i);
            position[i] = start + phase * (end - start);
        }
        ctx.writeNumericPrefix(out, position);
        ctx.set(out, 4, {});
        return;
    }
    std::array<double, 7> pose;
    for (int i = 0; i < 3; ++i) {
        const auto [start, end] = read(i);
        pose[i] = start + phase * (end - start);
    }
    blendRotation(read, phase, pose);
    ctx.writeNumericPrefix(out, pose);
}

void blend(Context &ctx, Value out, Value from, Value to, double phase) {
    const auto *a = ctx.inlinePrefix(from, 7);
    const auto *b = ctx.inlinePrefix(to, 7);
    if (a && b) {
        blendRows(ctx, out, [=](int i) {
            return std::pair{a[i].number(), b[i].number()};
        }, b[3].truth(), phase);
    } else {
        blendRows(ctx, out, [&](int i) {
            return std::pair{ctx.rawGet(from, i + 1).number(), ctx.rawGet(to, i + 1).number()};
        }, ctx.rawGet(to, 4).truth(), phase);
    }
}

Row blendPose(Context &ctx, const Row &in) {
    blend(ctx, in[0], in[1], in[2], in[3].number());
    return {in[0]};
}

void writeBlend(Context &ctx, Value out, Value node, Value row, Value from, Value to, Value revision, double phase) {
    const auto fresh = !row.truth();
    if (fresh)
        row = ctx.table();
    blend(ctx, row, from, to, phase);
    ctx.set(row, "version", revision);
    if (fresh)
        ctx.set(out, node, row);
}

Row interpolateInput(Context &ctx, const Row &in) {
    const auto groups = in[0], from = in[1], to = in[2], out = in[4];
    const auto phase = in[3].number();
    for (int index = 1;; ++index) {
        const auto group = ctx.rawGet(groups, index);
        if (group.isNil())
            break;
        const auto head = ctx.rawGet(group, 1);
        const auto previous = ctx.rawGet(from, head);
        const auto current = ctx.rawGet(to, head);
        const auto destination = ctx.rawGet(out, head);
        const auto previousVersion = ctx.rawGet(previous, "version");
        const auto currentVersion = ctx.rawGet(current, "version");
        Value revision = false;
        if (previousVersion == currentVersion) {
            revision = -currentVersion.number();
            if (destination.isTable() && ctx.rawGet(destination, "version") == revision)
                continue;
        }
        writeBlend(ctx, out, head, destination, previous, current, revision, phase);
        const auto count = static_cast<int>(ctx.length(group));
        for (int i = 2; i <= count; ++i) {
            const auto node = ctx.rawGet(group, i);
            writeBlend(ctx, out, node, ctx.rawGet(out, node), ctx.rawGet(from, node),
                       ctx.rawGet(to, node), revision, phase);
        }
    }
    return {out};
}

double coordinate(Context &ctx, Value row, int index) {
    const auto value = ctx.rawGet(row, index);
    return value.isNil() ? 0. : value.number();
}

double field(Context &ctx, Value row, const char *key) {
    const auto value = ctx.get(row, key);
    return value.isNil() ? 0. : value.number();
}

Vec position(Context &ctx, Value row, int first = 1) {
    return {coordinate(ctx, row, first), coordinate(ctx, row, first + 1), coordinate(ctx, row, first + 2)};
}

Vec axisField(Context &ctx, Value row, const char *x, const char *y, const char *z) {
    return {field(ctx, row, x), field(ctx, row, y), field(ctx, row, z)};
}

Quat rotation(Context &ctx, Value row) {
    const auto xyz = position(ctx, row, 4);
    return {xyz.x, xyz.y, xyz.z, coordinate(ctx, row, 7)};
}

void writePosition(Context &ctx, Value row, int first, Vec point) {
    ctx.set(row, first, point.x);
    ctx.set(row, first + 1, point.y);
    ctx.set(row, first + 2, point.z);
}

void writeRotation(Context &ctx, Value row, Quat q) {
    writePosition(ctx, row, 4, {q.x, q.y, q.z});
    ctx.set(row, 7, q.w);
}

using RotationFields = std::array<const char *, 4>;

Quat cachedRotation(Context &ctx, Value row, const RotationFields &keys) {
    return {field(ctx, row, keys[0]), field(ctx, row, keys[1]), field(ctx, row, keys[2]), field(ctx, row, keys[3])};
}

void saveRotation(Context &ctx, Value row, const RotationFields &keys, Quat q) {
    const std::array<double, 4> values{q.x, q.y, q.z, q.w};
    for (std::size_t axis = 0; axis < keys.size(); ++axis)
        ctx.set(row, keys[axis], values[axis]);
}

Vec direction(Vec value, Vec fallback) {
    const auto squared = value.squared();
    return squared < 1.e-14 ? fallback : value * (1 / std::sqrt(squared));
}

Quat swing(Vec from, Vec to) {
    // The component order matters at the antiparallel boundary.
    const auto w = 1 + from.x * to.x + from.y * to.y + from.z * to.z;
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

Vec originalPoint(Context &ctx, Value row, Value poses, int point) {
    auto sample = ctx.get(ctx.rawGet(row, point), "samplePose");
    if (!sample.truth())
        sample = ctx.rawGet(poses, ctx.rawGet(row, point + 4));
    return position(ctx, sample);
}

Axes originalAxes(Context &ctx, Value row, Value poses, Vec source, Vec next) {
    if (ctx.get(row, "tx").truth()) {
        const auto tangent = axisField(ctx, row, "tx", "ty", "tz");
        const auto width = ctx.get(row, "wx").truth() ?
            std::optional{axisField(ctx, row, "wx", "wy", "wz")} : std::nullopt;
        return {tangent, width};
    }
    return stripAxes({source, next, originalPoint(ctx, row, poses, 3), originalPoint(ctx, row, poses, 4)}, {0, 1, 0});
}

Quat publishSwing(Context &ctx, Value profile, Value row, Value poses, Value node, Vec a, Vec b, Vec next) {
    const auto contact = !ctx.get(profile, "refits").truth();
    auto frames = poses;
    bool garment = false;
    if (contact) {
        const auto states = ctx.get(row, "states");
        const auto garmentFrames = ctx.get(states, "garmentFrames");
        garment = garmentFrames.truth();
        const auto branch = garment ? garmentFrames : ctx.get(states, "branch");
        if (branch.truth())
            frames = branch;
    }
    const auto source = ctx.rawGet(frames, node);
    const auto baseline = rotation(ctx, source);
    const auto tip = ctx.get(row, "tip").truth();
    if (tip && !ctx.get(row, "swingRoot").truth() && !garment)
        return baseline;

    Vec axis;
    if (contact) {
        // A guided tip uses the incoming child edge.
        const auto edge = ctx.rawGet(row, tip ? 1 : 2);
        const auto animation = ctx.get(edge, "animation");
        axis = axisField(ctx, animation.truth() ? animation : edge, "ux", "uy", "uz");
        if (tip)
            std::swap(a, b);
    } else {
        axis = direction(next - position(ctx, source), {0, 0, 1});
    }
    return swing(axis, direction(b - a, axis)) * baseline;
}

bool sameRow(Context &ctx, Value prior, const std::array<Vec, 4> &points) {
    for (std::size_t i = 0; i < points.size(); ++i) {
        if (!(position(ctx, prior, static_cast<int>(i) * 3 + 1) == points[i]))
            return false;
    }
    return true;
}

void refreshSamples(Context &ctx, Value profile) {
    const auto samples = ctx.get(profile, "stripSamples");
    if (!samples.truth())
        return;
    const auto count = static_cast<int>(ctx.length(samples));
    for (int i = 1; i <= count; ++i) {
        const auto row = ctx.rawGet(samples, i);
        const auto a = position(ctx, ctx.get(row, "a"));
        const auto b = position(ctx, ctx.get(row, "b"));
        writePosition(ctx, row, 1, a + (b - a) * field(ctx, row, "t"));
    }
}

Row stripFrames(Context &ctx, const Row &in) {
    const auto profile = in[0], poses = in[1], overrides = in[2], selection = in[4];
    const auto selected = selection.truth();
    const auto rows = selected ? selection : ctx.get(profile, "stripRows");
    if (!rows.truth())
        return {};
    refreshSamples(ctx, profile);

    auto rotationState = ctx.get(profile, "stripRotation");
    if (!rotationState.truth()) {
        rotationState = ctx.table({0, 0, 0});
        ctx.set(profile, "stripRotation", rotationState);
    }
    const auto publish = in[3].truth();
    const auto capture = selected && !ctx.get(profile, "compact").truth();
    const auto reuse = !selected && ctx.get(profile, "provisional").truth();
    constexpr RotationFields poseKeys{"i", "j", "k", "w"};
    constexpr RotationFields deltaKeys{"x", "y", "z", "r"};
    bool reversible = false, rotationChanged = false;
    Quat delta;
    const auto count = static_cast<int>(ctx.length(rows));
    for (int i = 1; i <= count; ++i) {
        const auto row = ctx.rawGet(rows, i);
        const auto node = ctx.rawGet(row, 5);
        const auto sourceRow = ctx.rawGet(poses, node);
        const auto source = position(ctx, sourceRow);
        const auto baseline = rotation(ctx, sourceRow);
        const auto next = position(ctx, ctx.rawGet(poses, ctx.rawGet(row, 6)));
        std::array<Vec, 4> points;
        for (int j = 0; j < 4; ++j)
            points[j] = position(ctx, ctx.rawGet(row, j + 1));
        const auto prior = reuse || capture ? ctx.get(row, "provisional") : Value{};
        if (capture && prior.truth())
            ctx.set(prior, "valid", false);
        const auto out = ctx.rawGet(overrides, node);
        if (publish)
            writePosition(ctx, out, 1, points[0]);

        if (reuse && prior.truth() && ctx.get(prior, "valid").truth() && sameRow(ctx, prior, points)) {
            writeRotation(ctx, out, cachedRotation(ctx, prior, poseKeys));
            delta = cachedRotation(ctx, prior, deltaKeys);
            rotationChanged = true;
            reversible = ctx.get(prior, "reversible").truth();
            continue;
        }
        if (reversible && !selected && ctx.get(row, "reverse").truth() &&
            (source - next).squared() > 1.e-14 && (points[0] - points[1]).squared() > 1.e-14) {
            writeRotation(ctx, out, delta * baseline);
            reversible = false;
            continue;
        }

        const auto original = originalAxes(ctx, row, poses, source, next);
        const auto solved = stripAxes(points, original.tangent);
        reversible = false;
        if (!original.width || !solved.width) {
            if (publish)
                writeRotation(ctx, out, publishSwing(ctx, profile, row, poses, node, points[0], points[1], next));
            continue;
        }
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
        writeRotation(ctx, out, result);
        if (capture) {
            auto cache = prior;
            if (!cache.truth()) {
                cache = ctx.table();
                ctx.set(row, "provisional", cache);
            }
            for (int j = 0; j < 4; ++j)
                writePosition(ctx, cache, j * 3 + 1, points[j]);
            saveRotation(ctx, cache, poseKeys, result);
            saveRotation(ctx, cache, deltaKeys, delta);
            ctx.set(cache, "valid", true);
            ctx.set(cache, "reversible", reversible);
        }
    }
    if (rotationChanged)
        writeRotation(ctx, rotationState, delta);
    if (capture)
        ctx.set(profile, "provisional", true);
    return {true};
}

Vec inputVector(const Row &in, int first) {
    return {in[first].number(), in[first + 1].number(), in[first + 2].number()};
}

Row resultVector(Vec value) {
    return {value.x, value.y, value.z};
}

Vec limitCone(Vec axis, Vec candidate, double dot, double cosine, double sine) {
    const auto tangent = candidate - axis * std::clamp(dot, -1., 1.);
    const auto squared = tangent.squared();
    if (squared < 1.e-14)
        return axis;
    return axis * cosine + tangent * (1 / std::sqrt(squared)) * sine;
}

Row fitCone(Context &ctx, const Row &in) {
    const auto point = inputVector(in, 0);
    const auto parent = inputVector(in, 3);
    const auto axis = inputVector(in, 6);
    const auto length = in[9].number();
    const auto joint = in[10];
    const auto cosine = coordinate(ctx, joint, 4);
    auto candidate = direction(point - parent, axis);
    const auto dot = axis.dot(candidate);
    if (cosine > -1 && (dot < cosine || cosine > 1))
        candidate = limitCone(axis, candidate, dot, cosine, coordinate(ctx, joint, 5));
    return resultVector(parent + candidate * length);
}

Row coneDirection(Context &ctx, const Row &in) {
    const auto axis = inputVector(in, 0);
    const auto joint = in[7];
    const auto cosine = coordinate(ctx, joint, 4);
    const auto sine = coordinate(ctx, joint, 5);
    if (cosine == 1 && sine == 0)
        return resultVector(axis);
    return resultVector(limitCone(axis, inputVector(in, 3), in[6].number(), cosine, sine));
}

} // namespace

void installFrameKernels(Context &ctx) {
    const auto clocks = ctx.table();
    ctx.set(clocks, "live", ctx.function(liveStep));
    ctx.set(clocks, "contact", ctx.function(contactStep));
    ctx.set(clocks, "ordinary", ctx.function(ordinaryStep));
    ctx.setGlobal("IASPalClockKernels", clocks);

    const auto interpolation = ctx.table();
    ctx.set(interpolation, "blendPose", ctx.function(blendPose));
    ctx.set(interpolation, "interpolateInput", ctx.function(interpolateInput));
    ctx.setGlobal("IASPalInterpolationKernels", interpolation);

    const auto strips = ctx.table();
    ctx.set(strips, "stripFrames", ctx.function(stripFrames));
    ctx.set(strips, "fitCone", ctx.function(fitCone));
    ctx.set(strips, "coneDirection", ctx.function(coneDirection));
    ctx.setGlobal("IASPalStripFrameKernels", strips);
}

} // namespace ias::game::secondary
