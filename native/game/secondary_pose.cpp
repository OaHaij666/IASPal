#include "secondary_pose.hpp"
#include "secondary_value.hpp"
#include "../solver.h"

#include <array>
#include <cmath>
#include <stdexcept>

namespace ias::game::secondary {
namespace {

using Frame = std::array<double, 7>;

double number(Context &context, Value record, int index) {
    return context.rawGet(record, index).number();
}

Vec point(Context &context, Value record) {
    return {number(context, record, 1), number(context, record, 2), number(context, record, 3)};
}

Quat rotation(Context &context, Value record, int first = 4) {
    return {number(context, record, first), number(context, record, first + 1),
            number(context, record, first + 2), number(context, record, first + 3)};
}

Pose pose(Context &context, Value record) {
    return {point(context, record), rotation(context, record)};
}

Frame frame(Context &context, Value record) {
    return {number(context, record, 1), number(context, record, 2), number(context, record, 3),
            number(context, record, 4), number(context, record, 5), number(context, record, 6),
            number(context, record, 7)};
}

void writePoint(Context &context, Value record, Vec value) {
    context.set(record, 1, value.x);
    context.set(record, 2, value.y);
    context.set(record, 3, value.z);
}

void writeRotation(Context &context, Value record, Quat value, int first = 4) {
    context.set(record, first, value.x);
    context.set(record, first + 1, value.y);
    context.set(record, first + 2, value.z);
    context.set(record, first + 3, value.w);
}

void writePose(Context &context, Value record, Pose value) {
    writePoint(context, record, value.p);
    writeRotation(context, record, value.q);
}

void writeFrame(Context &context, Value record, const Frame &value) {
    for (int i = 0; i < 7; ++i)
        context.set(record, i + 1, value[i]);
}

Value optionalEntry(Context &context, Value table, Value key) {
    return table.truth() ? context.get(table, key) : Value{};
}

Value ensureEntry(Context &context, Value table, Value key) {
    if (const auto entry = context.rawGet(table, key); entry.truth())
        return entry;
    const auto entry = context.table();
    context.set(table, key, entry);
    return entry;
}

Vec transformPoint(Vec origin, Quat rotation, Vec position) {
    const auto [i, j, k, w] = rotation;
    const auto [x, y, z] = position;
    const auto [a, b, c] = Vec{i, j, k}.cross(position) * 2;
    return {origin.x + x + w*a + j*c - k*b, origin.y + y + w*b + k*a - i*c,
            origin.z + z + w*c + i*b - j*a};
}

Pose transform(Pose parent, Pose child) {
    return {transformPoint(parent.p, parent.q, child.p), parent.q * child.q};
}

bool close(const Frame &shared, const Frame &observed) {
    for (unsigned i = 0; i < shared.size(); ++i) {
        const auto delta = std::abs(shared[i] - observed[i]);
        if (delta <= 1.e-6)
            continue;
        if (i >= 3 || !(delta <= 1.e-4 && delta <= std::abs(shared[i]) * 0x1p-22))
            return false;
    }
    return true;
}

bool matches(Context &context, Value record, Quat q) {
    return context.rawGet(record, 1) == Value(q.x) && context.rawGet(record, 2) == Value(q.y) &&
           context.rawGet(record, 3) == Value(q.z) && context.rawGet(record, 4) == Value(q.w);
}

Value idleSample(Context &context, Value samples, Value warm, Value previous, Value fixed) {
    const auto usable = [&](Value sample) {
        return sample.truth() && sample != previous && sample != fixed;
    };
    if (warm.truth()) {
        const auto sample = context.rawGet(samples, warm);
        if (usable(sample))
            return sample;
    }
    for (int i = 1, count = static_cast<int>(context.length(samples)); i <= count; ++i) {
        const auto sample = context.rawGet(samples, i);
        if (usable(sample))
            return sample;
    }
    throw std::runtime_error("IASPal ran out of idle animation buffers");
}

struct SourceSamples {
    Value output, previous, input, captured;
    Value names, donors, raw, driverNodes, rotations, version;
    bool capture, stationary;
};

void sampleSources(Context &context, SourceSamples &samples, Value nodes) {
    for (int i = 1, count = static_cast<int>(context.length(nodes)); i <= count; ++i) {
        const auto node = context.rawGet(nodes, i);
        const auto output = ensureEntry(context, samples.output, node);
        const auto captured = optionalEntry(context, samples.captured, node);
        auto value = frame(context, captured.truth() ? captured : context.rawGet(samples.input, node));
        const auto name = optionalEntry(context, samples.names, node);
        if (name.truth()) {
            auto raw = captured;
            if (!raw.truth()) {
                raw = ensureEntry(context, samples.raw, node);
                writeFrame(context, raw, value);
                if (samples.capture)
                    context.set(samples.captured, node, raw);
            }
            const auto donor = context.rawGet(samples.donors, name);
            if (!donor.truth()) {
                context.set(samples.donors, name, raw);
            } else {
                const auto donorFrame = frame(context, donor);
                if (close(donorFrame, value))
                    value = donorFrame;
            }
        }

        const auto previous = optionalEntry(context, samples.previous, node);
        auto version = samples.version;
        if (previous.truth() && value == frame(context, previous))
            version = context.get(previous, "version");
        else
            samples.stationary = false;
        writeFrame(context, output, value);
        context.set(output, "version", version);
        if (samples.capture && !captured.truth() && !name.truth())
            context.set(samples.captured, node, samples.stationary ? previous : output);
        if (context.rawGet(samples.driverNodes, node).truth()) {
            const auto record = ensureEntry(context, samples.rotations, node);
            writeRotation(context, record, {value[3], value[4], value[5], value[6]}, 1);
        }
    }
}

void sampleExternal(Context &context, SourceSamples &samples, Value nodes) {
    for (int i = 1, count = static_cast<int>(context.length(nodes)); i <= count; ++i) {
        const auto node = context.rawGet(nodes, i);
        const auto q = rotation(context, context.rawGet(samples.input, node));
        const auto row = ensureEntry(context, samples.rotations, node);
        if (!matches(context, row, q))
            samples.stationary = false;
        writeRotation(context, row, q, 1);
    }
}

struct Descendants {
    Value input, output, localRotations, passive, rules, scratch, version;
    Value state, ruleRotation;
    bool garment;
};

void composeDescendant(Context &context, const Descendants &descendants, Value bone, Value version) {
    const auto node = context.rawGet(bone, 1);
    const auto parent = context.rawGet(bone, 2);
    Pose local{point(context, context.rawGet(bone, 3)), rotation(context, context.rawGet(bone, 4), 1)};
    if (context.rawGet(bone, 7).truth()) {
        const auto live = context.rawGet(descendants.passive, node);
        const auto base = pose(context, context.rawGet(descendants.input, parent));
        const auto world = pose(context, context.rawGet(descendants.input, node));
        local = transform({{}, base.q.inverse()}, {world.p - base.p, world.q});
        writePose(context, descendants.scratch, local);
        writePoint(context, context.rawGet(live, 1), local.p);
        writeRotation(context, context.rawGet(live, 2), local.q, 1);
    }
    const auto rule = context.rawGet(bone, 5);
    if (!descendants.garment && rule.truth()) {
        const auto adjustment = context.invoke(descendants.ruleRotation,
                                               {descendants.state, context.rawGet(descendants.rules, rule)})[0];
        local.q = local.q * rotation(context, adjustment, 1);
        writeRotation(context, ensureEntry(context, descendants.localRotations, node), local.q, 1);
    }

    const auto base = pose(context, context.rawGet(descendants.output, parent));
    const auto record = ensureEntry(context, descendants.output, node);
    writePose(context, record, transform(base, local));
    context.set(record, "version", version);
}

void sampleDescendants(Context &context, const Descendants &descendants, Value groups) {
    for (int i = 1, groupCount = static_cast<int>(context.length(groups)); i <= groupCount; ++i) {
        const auto group = context.rawGet(groups, i);
        const auto bones = context.get(group, "bones");
        const auto count = static_cast<int>(context.length(bones));
        if (count == 0)
            continue;
        const auto first = context.rawGet(descendants.output, context.rawGet(context.rawGet(bones, 1), 1));
        const auto root = context.rawGet(group, 1);
        const auto version = context.get(group, "driven").truth()
            ? descendants.version
            : context.get(context.rawGet(descendants.output, root), "version");
        if (first.truth() && context.get(first, "version") == version)
            continue;
        for (int j = 1; j <= count; ++j)
            composeDescendant(context, descendants, context.rawGet(bones, j), version);
    }
}

Value sample(Context &context, Value state, Value scope, Value sharedSources, Value ruleRotation) {
    const auto definition = context.get(state, "def");
    const auto previous = context.get(state, "previous");
    const auto warm = context.get(state, "warmSlot");
    const auto buffers = context.get(state, "samples");
    const auto result = idleSample(context, buffers, warm, previous, context.get(state, "lastFixed"));
    const Value version = context.get(state, "frame").number() + 1;
    context.set(state, "frame", version);

    const auto passive = context.get(state, "passive");
    const auto captured = context.get(state, "sampledInputs");
    const auto unit = context.get(state, "u");
    const auto input = context.get(unit, "input");
    const auto links = context.get(definition, "links");
    Value names, donors, raw;
    if (optionalEntry(context, scope, "components").truth() && optionalEntry(context, links, 1).truth() &&
        !context.get(definition, "dynamic").truth()) {
        const auto shared = context.invoke(sharedSources, {state, scope});
        names = shared[0];
        donors = shared[1];
        if (names.truth())
            raw = context.get(state, "rawSources");
    }
    auto sources = context.get(state, "sampleSources");
    if (!sources.truth())
        sources = context.get(definition, "sources");
    SourceSamples samples{result, previous, input, captured, names, donors, raw,
                          context.get(state, "driverNodes"), context.get(state, "rotations"), version,
                          optionalEntry(context, captured, "capture").truth(), previous.truth() && !passive.truth()};
    sampleSources(context, samples, sources);
    sampleExternal(context, samples, context.get(state, "externalDrivers"));
    if (samples.stationary)
        return previous;

    const Descendants descendants{input, result, context.get(state, "localRot"), passive,
                                  context.get(definition, "rules"), context.get(unit, "scratch"), version,
                                  state, ruleRotation, context.get(state, "garment").truth()};
    sampleDescendants(context, descendants, context.get(state, "poseGroups"));
    if (warm.truth())
        context.set(state, "warmSlot", warm.number() < 5 ? Value(warm.number() + 1) : Value{});
    return result;
}

Row bindSample(Context &context, const Row &args) {
    const auto sharedSources = context.cell(args[0]);
    const auto ruleRotation = context.cell(args[1]);
    return {context.function([sharedSources, ruleRotation](Context &ctx, const Row &row) -> Row {
        return {sample(ctx, row[0], row[1], sharedSources->value, ruleRotation->value)};
    }, {sharedSources, ruleRotation})};
}

Quat normalized(Quat q) {
    const auto [x, y, z, w] = q;
    const auto length = std::sqrt(x*x + y*y + z*z + w*w);
    if (length < 1.e-8)
        return {};
    return {x/length, y/length, z/length, w/length};
}

Value storePosition(Context &context, Value positions, Value node, Vec p) {
    const auto row = context.table({p.x, p.y, p.z});
    context.set(positions, node, row);
    return row;
}

Value storeRotation(Context &context, Value rotations, Value node, Quat q) {
    q = normalized(q);
    const auto row = context.table({q.x, q.y, q.z, q.w});
    context.set(rotations, node, row);
    return row;
}

void inherit(Context &context, Value scratch, Value resolved, Value node, Value parent, Pose child) {
    const auto world = ensureEntry(context, scratch, node);
    writePose(context, world, transform(pose(context, parent), child));
    context.set(resolved, node, world);
}

Row publishPose(Context &context, const Row &args) {
    const auto state = args[0], poses = args[1], overrides = args[2], anchorParents = args[3], group = args[4];
    const auto resolved = context.get(state, "written");
    const auto bones = context.get(context.get(state, "def"), "localBones");
    const auto unit = context.get(state, "u");
    const auto positions = context.get(unit, "positions");
    const auto rotations = context.get(unit, "rotations");
    const auto indices = optionalEntry(context, group, "outputMap");
    const auto count = static_cast<int>(context.length(bones));
    Value writes;
    if (indices.truth()) {
        const auto replay = context.get(group, "replay");
        if (replay.truth()) {
            context.set(group, "replay", {});
            for (int i = 1; i <= count; ++i) {
                const auto node = context.rawGet(context.rawGet(bones, i), 1);
                const auto slot = context.rawGet(indices, node).number();
                context.set(positions, node, context.rawGet(replay, slot));
                context.set(rotations, node, context.rawGet(replay, -slot));
            }
            return {};
        }
        writes = ensureEntry(context, group, "writes");
    }

    const auto passive = context.get(state, "passive");
    const auto scratch = context.get(state, "inherited");
    const auto localRotations = context.get(state, "localRot");
    for (int i = 1; i <= count; ++i) {
        const auto bone = context.rawGet(bones, i);
        const auto node = context.rawGet(bone, 1);
        const auto parent = context.rawGet(bone, 2);
        const auto inherited = context.rawGet(resolved, parent);
        const auto driven = context.rawGet(overrides, node);
        const bool hasParent = inherited.truth();
        if (context.rawGet(bone, 7).truth()) {
            if (hasParent) {
                const auto live = context.rawGet(passive, node);
                const auto q = context.rawGet(localRotations, node);
                inherit(context, scratch, resolved, node, inherited,
                        {point(context, context.rawGet(live, 1)),
                         rotation(context, q.truth() ? q : context.rawGet(live, 2), 1)});
            } else {
                context.set(resolved, node, inherited);
            }
        } else if (driven.truth()) {
            auto base = inherited;
            if (!hasParent) {
                base = optionalEntry(context, anchorParents, node);
                if (!base.truth())
                    base = context.rawGet(poses, parent);
            }
            const auto parentPose = pose(context, base);
            const auto q = parentPose.q.inverse();
            const auto p = storePosition(context, positions, node, q.rotate(point(context, driven) - parentPose.p));
            const auto r = storeRotation(context, rotations, node, q * rotation(context, driven));
            if (writes.truth()) {
                const auto slot = context.rawGet(indices, node).number();
                context.set(writes, slot, p);
                context.set(writes, -slot, r);
            }
            context.set(resolved, node, driven);
        } else {
            const auto p = point(context, context.rawGet(bone, 3));
            const auto localRotation = context.rawGet(localRotations, node);
            const auto q = rotation(context, localRotation.truth() ? localRotation : context.rawGet(bone, 4), 1);
            storePosition(context, positions, node, p);
            storeRotation(context, rotations, node, q);
            if (hasParent)
                inherit(context, scratch, resolved, node, inherited, {p, q});
            else
                context.set(resolved, node, {});
        }
    }
    if (writes.truth())
        context.set(group, "published", context.get(group, "history"));
    return {};
}

// Display poses for independent chains are retained in their anchor frames.
struct RotationMatrix {
    explicit RotationMatrix(Quat q) {
        const auto [x, y, z, w] = q;
        const double xx = 2*x*x, yy = 2*y*y, zz = 2*z*z;
        const double xy = 2*x*y, xz = 2*x*z, yz = 2*y*z;
        const double wx = 2*w*x, wy = 2*w*y, wz = 2*w*z;
        rows = {Vec{1 - yy - zz, xy - wz, xz + wy}, Vec{xy + wz, 1 - xx - zz, yz - wx},
                Vec{xz - wy, yz + wx, 1 - xx - yy}};
    }

    Vec local(Vec value) const {
        const auto [x, y, z] = value;
        return {rows[0].x*x + rows[1].x*y + rows[2].x*z, rows[0].y*x + rows[1].y*y + rows[2].y*z,
                rows[0].z*x + rows[1].z*y + rows[2].z*z};
    }

    Vec world(Vec origin, Vec value) const {
        const auto [x, y, z] = value;
        return {origin.x + rows[0].x*x + rows[0].y*y + rows[0].z*z,
                origin.y + rows[1].x*x + rows[1].y*y + rows[1].z*z,
                origin.z + rows[2].x*x + rows[2].y*y + rows[2].z*z};
    }

    std::array<Vec, 3> rows;
};

Pose displayAnchor(Context &context, Value nodes, Value animated, Value overrides) {
    const auto root = context.get(nodes, "root");
    auto anchor = pose(context, context.rawGet(animated, root));
    if (const auto attachment = context.get(nodes, "attach"); attachment.truth()) {
        const auto source = pose(context, context.rawGet(animated, attachment));
        const auto target = pose(context, context.rawGet(overrides, attachment));
        const auto delta = target.q * source.q.inverse();
        // Attachment offsets rotate about the source before translating.
        anchor = {target.p + delta.rotate(anchor.p - source.p), delta * anchor.q};
        writeRotation(context, context.get(nodes, "delta"), delta);
        writePose(context, context.get(nodes, "frame"), anchor);
    }
    return anchor;
}

Vec mix(Vec old, Vec current, double phase) {
    return old + (current - old) * phase;
}

void blendPose(Context &context, Value output, Value prior, Value current, double phase) {
    writePoint(context, output, mix(point(context, prior), point(context, current), phase));
    if (!context.rawGet(current, 4).truth()) {
        context.set(output, 4, {});
        return;
    }
    auto [x, y, z, w] = rotation(context, prior);
    auto [i, j, k, s] = rotation(context, current);
    if (x*i + y*j + z*k + w*s < 0) {
        i = -i;
        j = -j;
        k = -k;
        s = -s;
    }
    x += phase*(i - x);
    y += phase*(j - y);
    z += phase*(k - z);
    w += phase*(s - w);
    const auto norm = 1 / std::sqrt(x*x + y*y + z*z + w*w);
    writeRotation(context, output, {x*norm, y*norm, z*norm, w*norm});
}

void copyPose(Context &context, Value output, Value input) {
    if (output != input)
        for (int i = 1; i <= 7; ++i)
            context.set(output, i, context.rawGet(input, i));
}

Row anchorLocal(Context &context, const Row &args) {
    const auto state = args[0], animated = args[1], overrides = args[2];
    const auto output = args[3].truth() ? args[3] : context.table();
    auto groups = args[4];
    if (!groups.truth() && overrides == output)
        groups = context.get(state, "reverseAnchors");
    if (!groups.truth())
        groups = context.get(state, "anchors");
    const auto samples = context.get(state, "positionSamples").truth();
    const auto exact = samples && !context.get(state, "sampleSources").truth();
    const auto locals = context.get(state, "localNodes");
    for (int group = 1, count = static_cast<int>(context.length(groups)); group <= count; ++group) {
        const auto nodes = context.rawGet(groups, group);
        const auto anchor = displayAnchor(context, nodes, animated, overrides);
        const auto inverse = anchor.q.inverse();
        const RotationMatrix matrix(anchor.q);
        const auto positions = exact ? Value{} : context.get(nodes, "positions");
        for (int i = 1, size = static_cast<int>(context.length(nodes)); i <= size; ++i) {
            const auto node = context.rawGet(nodes, i);
            const auto source = context.rawGet(overrides, node);
            const auto target = ensureEntry(context, output, node);
            if (optionalEntry(context, locals, node).truth()) {
                copyPose(context, target, source);
            } else {
                const auto delta = point(context, source) - anchor.p;
                const auto exactPoint = exact || optionalEntry(context, positions, node) == Value(1);
                if (!exactPoint && !samples && context.rawGet(source, 4).truth()) {
                    const auto q = inverse * rotation(context, source);
                    writePose(context, target, {transformPoint({}, inverse, delta), q});
                } else {
                    writePoint(context, target, exactPoint ? transformPoint({}, inverse, delta) : matrix.local(delta));
                    context.set(target, 4, {});
                }
            }
        }
    }
    return {output};
}

void relativeWorld(Context &context, Value nodes, Value relative, Value output,
                   Value prior, Value current, double phase) {
    for (int i = 1, count = static_cast<int>(context.length(nodes)); i <= count; ++i) {
        const auto node = context.rawGet(nodes, i);
        if (prior.truth() && phase != 0) {
            const auto target = context.rawGet(relative, i);
            blendPose(context, target, context.rawGet(prior, node), context.rawGet(current, node), phase);
            context.set(output, node, target);
        } else {
            context.set(output, node, context.rawGet(prior.truth() ? prior : current, node));
        }
    }
}

Row anchorWorld(Context &context, const Row &args) {
    const auto state = args[0], animated = args[1], prior = args[2], current = args[3];
    const auto phase = args[4].number();
    const auto lead = phase + 1. / 3;
    const auto output = context.get(state, "shown");
    const auto groups = context.get(state, "anchors");
    const auto samples = context.get(state, "positionSamples").truth();
    const auto exact = samples && !context.get(state, "sampleSources").truth();
    const auto collisions = optionalEntry(context, context.get(state, "display"), "collisionNodes");
    const auto scratch = prior.truth() && !samples ? context.get(state, "blendScratch") : Value{};
    for (int group = 1, count = static_cast<int>(context.length(groups)); group <= count; ++group) {
        const auto nodes = context.rawGet(groups, group);
        if (const auto relative = context.get(nodes, "relative"); relative.truth()) {
            relativeWorld(context, nodes, relative, output, prior, current, phase);
            continue;
        }
        const auto anchor = displayAnchor(context, nodes, animated, output);
        const RotationMatrix matrix(anchor.q);
        const auto positions = exact ? Value{} : context.get(nodes, "positions");
        for (int i = 1, size = static_cast<int>(context.length(nodes)); i <= size; ++i) {
            const auto node = context.rawGet(nodes, i);
            auto source = context.rawGet(current, node);
            const auto target = ensureEntry(context, output, node);
            const auto exactPoint = exact || optionalEntry(context, positions, node) == Value(1);
            if (!exactPoint && !samples && context.rawGet(source, 4).truth()) {
                if (prior.truth()) {
                    blendPose(context, scratch, context.rawGet(prior, node), source,
                              optionalEntry(context, collisions, node).truth() ? lead : phase);
                    source = scratch;
                }
                const auto q = anchor.q * rotation(context, source);
                writePose(context, target, {transformPoint(anchor.p, anchor.q, point(context, source)), q});
            } else {
                auto position = point(context, source);
                if (prior.truth())
                    position = mix(point(context, context.rawGet(prior, node)), position, lead);
                writePoint(context, target, exactPoint ? transformPoint(anchor.p, anchor.q, position)
                                                        : matrix.world(anchor.p, position));
                context.set(target, 4, {});
            }
        }
    }
    return {output};
}

} // namespace

void installPoseKernels(Context &context) {
    context.setGlobal("IASPalBindSampleKernel", context.function(bindSample));
    context.setGlobal("IASPalWritePose", context.function(publishPose));

    const auto anchor = context.table();
    context.set(anchor, "anchorLocal", context.function(anchorLocal));
    context.set(anchor, "anchorWorld", context.function(anchorWorld));
    context.setGlobal("IASPalAnchorKernels", anchor);
}

} // namespace ias::game::secondary
