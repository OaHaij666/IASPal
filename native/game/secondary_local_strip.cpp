#include "secondary_local_strip.hpp"

#include "secondary_chain.hpp"
#include "secondary_value.hpp"
#include "../solver.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>
#include <vector>

namespace ias::game::secondary {
namespace {

Vec vector(Context& context, Value row, int first) {
    return {context.rawGet(row, first).number(), context.rawGet(row, first + 1).number(),
            context.rawGet(row, first + 2).number()};
}

Vec vector(Context& context, Value row, const char* x, const char* y, const char* z) {
    return {context.get(row, x).number(), context.get(row, y).number(), context.get(row, z).number()};
}

Quat rotation(Context& context, Value row) {
    const auto axis = vector(context, row, 4);
    return {axis.x, axis.y, axis.z, context.rawGet(row, 7).number()};
}

void setVector(Context& context, Value row, int first, Vec value) {
    context.set(row, first, value.x);
    context.set(row, first + 1, value.y);
    context.set(row, first + 2, value.z);
}

Vec direction(Vec value, Vec fallback) {
    const double squared = value.squared();
    return squared < 1.e-14 ? fallback : value * (1 / std::sqrt(squared));
}

Quat swing(Vec from, Vec to) {
    const double w = 1 + from.x * to.x + from.y * to.y + from.z * to.z;
    auto axis = from.cross(to);
    if (w < 1.e-7) {
        axis = direction(std::abs(from.x) < .8 ? Vec{0, from.z, -from.y} : Vec{-from.z, 0, from.x}, {0, 0, 1});
        return {axis.x, axis.y, axis.z, 0};
    }
    const double factor = 1 / std::sqrt(axis.squared() + w * w);
    axis = axis * factor;
    return {axis.x, axis.y, axis.z, w * factor};
}

Vec fitCone(Vec point, Vec parent, Vec axis, double length, double cosine, double sine) {
    auto candidate = direction(point - parent, axis);
    if (cosine > -1) {
        double cos = axis.dot(candidate);
        if (cos < cosine || cosine > 1) {
            cos = std::clamp(cos, -1., 1.);
            const auto tangent = candidate - axis * cos;
            const double distance = tangent.squared();
            candidate = distance < 1.e-14 ? axis :
                axis * cosine + tangent * (1 / std::sqrt(distance)) * sine;
        }
    }
    return parent + candidate * length;
}

struct StaticContact {
    Vec start, axis, low, high;
    double reciprocal, radius, radiusSquared;
    bool plane, inside;

    Vec project(Vec point, Vec fallback) const {
        if (!(point.x > low.x && point.x < high.x &&
              point.z > low.z && point.z < high.z &&
              point.y > low.y && point.y < high.y))
            return point;
        auto delta = point - start;
        if (plane) {
            const double push = radius - delta.dot(axis);
            return push > 0 ? point + axis * push : point;
        }
        delta = delta - axis * std::clamp(delta.dot(axis) * reciprocal, 0., 1.);
        const double squared = delta.squared();
        if ((inside && squared > radiusSquared) || (!inside && squared < radiusSquared))
            return point - delta + direction(delta, fallback) * radius;
        return point;
    }
};

StaticContact readContact(Context& context, Value entry) {
    const auto collider = context.rawGet(entry, 1);
    return {vector(context, collider, 1), vector(context, collider, 4),
            vector(context, collider, 10), vector(context, collider, 13),
            context.rawGet(collider, 7).number(), context.rawGet(entry, 2).number(), context.rawGet(entry, 3).number(),
            context.rawGet(collider, 9).number() == 2, context.get(entry, "inside").truth()};
}

} // namespace

Vec projectStaticContacts(Context& context, Value row, Vec point, Vec parent, Vec axis, int budget) {
    const auto contacts = context.get(row, "contacts");
    const auto count = context.length(contacts);
    if (count == 0)
        return point;

    // Keep short masks on the stack and retain authored order in either storage.
    std::array<StaticContact, 8> local;
    std::vector<StaticContact> extra;
    auto* mask = local.data();
    if (count > local.size()) {
        extra.resize(count);
        mask = extra.data();
    }
    for (std::size_t i = 0; i < count; ++i)
        mask[i] = readContact(context, context.rawGet(contacts, i + 1));

    const auto joint = context.get(row, "joint");
    const auto oriented = context.get(row, "axis");
    const auto length = context.get(row, "len").number();
    const auto cosine = context.rawGet(joint, 4).number();
    const auto sine = context.rawGet(joint, 5).number();
    for (int iteration = 0; iteration < budget; ++iteration) {
        auto projected = point;
        for (std::size_t i = 0; i < count; ++i)
            projected = mask[i].project(projected, axis);
        const auto delta = projected - point;
        if (std::abs(delta.x) + std::abs(delta.y) + std::abs(delta.z) < 1.e-6)
            break;
        const auto fitted = oriented.truth() ?
            fitOrientedPosition(context, joint, oriented, projected, parent, axis, length) :
            fitCone(projected, parent, axis, length, cosine, sine);
        if (fitted == point)
            break;
        point = fitted;
    }
    return point;
}

namespace {

Row staticContacts(Context& context, const Row& args) {
    const Vec point{args[1].number(), args[2].number(), args[3].number()};
    const Vec parent{args[4].number(), args[5].number(), args[6].number()};
    const Vec axis{args[7].number(), args[8].number(), args[9].number()};
    const auto projected = projectStaticContacts(context, args[0], point, parent, axis,
                                                 static_cast<int>(args[10].number()));
    return {projected.x, projected.y, projected.z};
}

struct Segment {
    int node;
    double length, stiffness, damping, cosine, sine;
    Vec direction, axis;
    Pose rest;
    bool authoredAxis;
};

struct Strip {
    std::vector<Segment> segments;
    Vec force;
    bool bend;
};

struct Frame {
    Vec position;
    std::array<Vec, 3> basis;

    Vec rotate(Vec point) const {
        return {basis[0].dot(point), basis[1].dot(point), basis[2].dot(point)};
    }
};

Frame readFrame(Context& context, Value row) {
    return {vector(context, row, 1),
            {vector(context, row, 8), vector(context, row, 11), vector(context, row, 14)}};
}

void publish(Context& context, Value output, const Segment& joint, Vec position, Quat turn) {
    const auto row = context.rawGet(output, joint.node);
    setVector(context, row, 1, position);
    const auto q = turn * joint.rest.q;
    setVector(context, row, 4, {q.x, q.y, q.z});
    context.set(row, 7, q.w);
}

// Integrate in the current rigid root frame. The two position samples are
// retained in their respective historical frames until this step.
void integrate(Context& context, Value states, const Strip& strip, Value plan, Value output) {
    const auto currentFrame = readFrame(context, context.get(plan, "a"));
    const auto priorFrame = readFrame(context, context.get(plan, "b"));
    const auto force = rotation(context, context.get(plan, "inv")).rotate(strip.force);
    const bool shouldPublish = output.truth();
    Vec parent, previousParent;
    Quat bend;
    for (std::size_t n = 0; n < strip.segments.size(); ++n) {
        const auto& joint = strip.segments[n];
        const auto row = context.rawGet(states, n + 2);
        const auto previous = vector(context, row, 1);
        auto axis = bend.rotate(joint.direction);
        const auto rest = joint.rest.p;
        const auto goal = strip.bend ? previousParent + axis * joint.length : rest;
        const double damping = joint.damping;
        auto point = currentFrame.rotate(previous * (2 - damping) - rest * damping) +
            (currentFrame.position * 2 - priorFrame.position - priorFrame.rotate(vector(context, row, 4))) *
                (1 - damping) + rest * damping + force;
        point = point + (goal - point) * joint.stiffness;
        previousParent = currentFrame.rotate(previous);
        setVector(context, row, 4, previous);
        if (joint.authoredAxis)
            axis = direction(bend.rotate(joint.axis), joint.direction);
        point = fitCone(point, parent, axis, joint.length, joint.cosine, joint.sine);
        setVector(context, row, 1, point);
        const bool last = n + 1 == strip.segments.size();
        if ((strip.bend && !last) || (shouldPublish && n != 0)) {
            const auto turn = swing(joint.direction, direction(point - parent, joint.direction));
            if (strip.bend && !last)
                bend = turn;
            if (shouldPublish && n != 0)
                publish(context, output, strip.segments[n - 1], parent, turn);
        }
        if (shouldPublish && last)
            publish(context, output, joint, point, {});
        parent = point;
    }
}

Row bindStrip(Context& context, const Row& args) {
    const auto states = args[0];
    const auto count = context.length(states);
    for (std::size_t n = 2; n <= count; ++n) {
        const auto row = context.rawGet(states, n);
        // Contacted chains use the shared projection schedule.
        if (context.length(context.get(row, "contacts")) != 0)
            return {};
    }

    const auto chain = context.get(states, "chain");
    Strip strip{{}, vector(context, context.get(chain, "force"), 1), context.get(chain, "bend").truth()};
    strip.segments.reserve(count > 0 ? count - 1 : 0);
    for (std::size_t n = 2; n <= count; ++n) {
        const auto row = context.rawGet(states, n);
        const auto joint = context.get(row, "joint");
        const auto rest = context.get(row, "rest");
        const bool authored = context.get(row, "rx").truth();
        strip.segments.push_back({
            static_cast<int>(context.get(row, "node").number()), context.get(row, "len").number(),
            context.rawGet(joint, 2).number(), context.rawGet(joint, 3).number(),
            context.rawGet(joint, 4).number(), context.rawGet(joint, 5).number(),
            vector(context, row, "ux", "uy", "uz"), authored ? vector(context, row, "rx", "ry", "rz") : Vec{},
            {vector(context, rest, 1), rotation(context, rest)}, authored});
    }
    auto* stateRoot = context.cell(states);
    return {context.function([stateRoot, strip = std::move(strip)](Context& runtime, const Row& frame) {
        integrate(runtime, stateRoot->value, strip, frame[0], frame[1]);
        return Row{};
    }, {stateRoot})};
}

} // namespace

void installLocalStrip(Context& context) {
    context.setGlobal("IASPalBindStripKernel", context.function(bindStrip));
    context.setGlobal("IASPalBindStaticContacts", context.function([](Context& runtime, const Row&) {
        return Row{runtime.function(staticContacts)};
    }));
}

} // namespace ias::game::secondary
