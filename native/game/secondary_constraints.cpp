#include "secondary_constraints.hpp"

#include "../solver.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <utility>

namespace ias::game::secondary {
namespace {

struct Bounds {
    Vec low, high;

    bool excludes(Vec point) const {
        return point.x < low.x || point.x > high.x || point.y < low.y || point.y > high.y ||
               point.z < low.z || point.z > high.z;
    }

    bool overlaps(const Bounds &other) const {
        return low.x <= other.high.x && high.x >= other.low.x && low.y <= other.high.y &&
               high.y >= other.low.y && low.z <= other.high.z && high.z >= other.low.z;
    }

    void include(const Bounds &other) {
        if (other.low.x < low.x) low.x = other.low.x;
        if (other.low.y < low.y) low.y = other.low.y;
        if (other.low.z < low.z) low.z = other.low.z;
        if (other.high.x > high.x) high.x = other.high.x;
        if (other.high.y > high.y) high.y = other.high.y;
        if (other.high.z > high.z) high.z = other.high.z;
    }

    void expand(double margin) {
        low = low - Vec{margin, margin, margin};
        high = high + Vec{margin, margin, margin};
    }
};

double number(Context &context, Value row, const char *key) {
    return context.get(row, key).number();
}

double number(Context &context, Value row, std::size_t index) {
    return context.rawGet(row, index).number();
}

Vec vector(Context &context, Value row, std::size_t first = 1) {
    if (const auto *prefix = context.inlinePrefix(row, first + 2)) {
        const auto *v = prefix + first - 1;
        return {v[0].number(), v[1].number(), v[2].number()};
    }
    return {number(context, row, first), number(context, row, first + 1), number(context, row, first + 2)};
}

Vec fields(Context &context, Value row, const char *x, const char *y, const char *z) {
    return {number(context, row, x), number(context, row, y), number(context, row, z)};
}

void storeVector(Context &context, Value row, Vec value) {
    context.writeNumericPrefix<3>(row, {value.x, value.y, value.z});
}

void storeFields(Context &context, Value row, const char *x, const char *y, const char *z, Vec value) {
    context.set(row, x, value.x);
    context.set(row, y, value.y);
    context.set(row, z, value.z);
}

Bounds bounds(Context &context, Value row) {
    if (const auto *v = context.inlinePrefix(row, 6)) {
        return {{v[0].number(), v[1].number(), v[2].number()},
                {v[3].number(), v[4].number(), v[5].number()}};
    }
    return {vector(context, row), vector(context, row, 4)};
}

void storeBounds(Context &context, Value row, const Bounds &box) {
    context.writeNumericPrefix<6>(row, {box.low.x, box.low.y, box.low.z, box.high.x, box.high.y, box.high.z});
}

bool overlaps(Context &context, Value row, const Bounds &box) {
    if (const auto *v = context.inlinePrefix(row, 6)) {
        return v[0].number() <= box.high.x && v[3].number() >= box.low.x &&
               v[1].number() <= box.high.y && v[4].number() >= box.low.y &&
               v[2].number() <= box.high.z && v[5].number() >= box.low.z;
    }
    return number(context, row, 1) <= box.high.x && number(context, row, 4) >= box.low.x &&
           number(context, row, 2) <= box.high.y && number(context, row, 5) >= box.low.y &&
           number(context, row, 3) <= box.high.z && number(context, row, 6) >= box.low.z;
}

Row updateColliderBounds(Context &context, const Row &arguments) {
    const auto profile = arguments[0];
    const auto fat = context.get(context.get(profile, "fat"), arguments[1]);
    auto box = bounds(context, arguments[2]);
    if (context.get(fat, 1).truth()) {
        const auto cached = bounds(context, fat);
        if (!(box.low.x < cached.low.x || box.low.y < cached.low.y || box.low.z < cached.low.z ||
              box.high.x > cached.high.x || box.high.y > cached.high.y || box.high.z > cached.high.z))
            return {};
    }
    const auto clock = context.get(profile, "clockGuard");
    box.expand(clock.truth() && context.get(clock, "fixed").truth() ? .005 : .015);
    storeBounds(context, fat, box);
    context.set(profile, "generation", number(context, profile, "generation") + 1);
    return {};
}

Vec rotate(Vec q, double w, Vec v) {
    const auto [a, b, c] = q.cross(v) * 2;
    return {v.x + w * a + q.y * c - q.z * b,
            v.y + w * b + q.z * a - q.x * c,
            v.z + w * c + q.x * b - q.y * a};
}

Row edgeFrame(Context &context, const Row &arguments) {
    updateAnimatedEdge(context, arguments[0], arguments[1], arguments[2], arguments[3]);
    return {};
}

bool escapedParticleBounds(Context &context, Value row, bool checkOld, const Bounds &allowed) {
    if (allowed.excludes(vector(context, row)))
        return true;
    if (!checkOld)
        return false;
    const auto before = context.get(row, "before");
    return context.get(before, 1).truth() && allowed.excludes(vector(context, before));
}

Bounds buildParticleBounds(Context &context, Value row, const Bounds &previous, Bounds &allowed) {
    const auto old = context.get(row, "before");
    const auto current = vector(context, row);
    const auto x = context.get(old, 1), y = context.get(old, 2), z = context.get(old, 3);
    Bounds swept{{x.truth() ? x.number() : current.x, y.truth() ? y.number() : current.y,
                  z.truth() ? z.number() : current.z}, current};
    if (swept.low.x > swept.high.x) std::swap(swept.low.x, swept.high.x);
    if (swept.low.y > swept.high.y) std::swap(swept.low.y, swept.high.y);
    if (swept.low.z > swept.high.z) std::swap(swept.low.z, swept.high.z);
    swept.expand(.015);
    allowed = swept;
    storeFields(context, row, "minX", "minY", "minZ", swept.low);
    storeFields(context, row, "maxX", "maxY", "maxZ", swept.high);
    swept.expand(number(context, row, "r"));
    const auto box = context.get(row, "box");
    if (box.truth())
        storeBounds(context, box, swept);
    const auto segment = context.get(row, "segmentBox");
    if (segment.truth()) {
        auto combined = previous;
        combined.include(swept);
        storeBounds(context, segment, combined);
    }
    return swept;
}

Bounds buildChainBounds(Context &context, Value states, Value chain, std::vector<Bounds> &cache) {
    Bounds whole{}, previous{};
    for (std::size_t i = 1; i < cache.size(); ++i) {
        previous = buildParticleBounds(context, context.get(states, i), previous, cache[i]);
        if (i == 1) whole = previous;
        else whole.include(previous);
    }
    if (cache.size() > 1)
        storeBounds(context, chain, whole);
    cache[0] = whole;
    return whole;
}

Value buildGroup(Context &context, Value states, Value group, Value collider, Value clock) {
    if (clock.truth() && context.get(clock, collider).truth())
        context.set(clock, "fixed", true);
    const auto layout = context.table();
    const auto entries = context.length(group);
    for (std::size_t j = 1; j <= entries; ++j) {
        const auto member = number(context, group, j);
        const auto node = static_cast<std::size_t>(std::abs(member));
        const auto a = context.get(states, node - 1), b = context.get(states, node);
        const bool edge = member > 0;
        const auto pair = context.table();
        context.set(pair, "node", node);
        context.set(pair, "collider", collider);
        context.set(pair, "group", group);
        context.set(pair, "useEdge", edge);
        context.set(pair, "moveParent", edge && node > 2);
        context.set(pair, "rA", context.get(a, "r"));
        context.set(pair, "rB", context.get(b, "r"));
        context.set(pair, "a", a);
        context.set(pair, "b", b);
        context.set(pair, "box", context.get(b, edge ? "segmentBox" : "box"));
        context.set(layout, j, pair);
    }
    return layout;
}

std::size_t collectActiveGroups(Context &context, Value states, Value profile, Value active,
                               const Bounds &whole) {
    auto layouts = context.get(states, "contactGroups");
    if (!layouts.truth()) {
        layouts = context.table();
        context.set(states, "contactGroups", layouts);
    }
    const auto groups = context.get(states, "groups");
    const auto allBounds = context.get(profile, "fat"), clock = context.get(profile, "clockGuard");
    const auto hits = context.get(states, "hits"), tick = context.get(states, "tick");
    std::size_t used = 0;
    const auto groupCount = context.length(groups);
    for (std::size_t i = 1; i <= groupCount; ++i) {
        const auto group = context.get(groups, i);
        const auto collider = context.get(group, "collider");
        const auto fat = context.get(allBounds, collider);
        const bool unbounded = !context.get(fat, 1).truth();
        const auto box = unbounded ? Bounds{} : bounds(context, fat);
        if (!unbounded && context.get(hits, group) != tick && !whole.overlaps(box))
            continue;
        auto layout = context.get(layouts, i);
        if (!layout.truth()) {
            // The simulation and display clocks retain independent witnesses.
            layout = buildGroup(context, states, group, collider, clock);
            context.set(layouts, i, layout);
        }
        const auto pairs = context.length(layout);
        for (std::size_t j = 1; j <= pairs; ++j) {
            const auto pair = context.get(layout, j);
            if (unbounded || overlaps(context, context.get(pair, "box"), box) ||
                (context.get(pair, "tick") == tick &&
                 (context.get(pair, "t").truth() || context.get(pair, "pointV").truth())))
                context.set(active, ++used, pair);
        }
    }
    return used;
}

Row activeContacts(Context &context, const Row &arguments) {
    const auto states = arguments[0], profile = arguments[1], start = arguments[2];
    const auto first = start.truth() ? static_cast<std::size_t>(start.number()) : 1;
    const auto particles = context.length(states);
    auto chain = context.get(states, "bounds");
    const auto generation = context.get(profile, "generation");
    const auto active = context.get(states, "active");
    bool rebuild = !chain.truth();
    std::vector<Bounds> *cache = nullptr;
    if (!rebuild) {
        cache = static_cast<std::vector<Bounds> *>(context.attachment(chain).get());
        rebuild = !cache || cache->size() != particles + 1;
        const bool checkOld = !start.truth() && context.get(states, "unchecked").truth();
        for (auto i = first; i <= particles && !rebuild; ++i) {
            const auto row = context.get(states, i);
            rebuild = escapedParticleBounds(context, row, checkOld, (*cache)[i]);
        }
        context.set(states, "unchecked", {});
        if (!rebuild && context.get(states, "generation") == generation)
            return {active};
    }
    context.set(states, "generation", generation);
    if (!chain.truth()) {
        chain = context.table();
        context.set(states, "bounds", chain);
    }
    if (!cache || cache->size() != particles + 1) {
        // The cache is owned by the chain bounds and is released on reset.
        auto &attachment = context.attachment(chain);
        auto replacement = std::make_shared<std::vector<Bounds>>(particles + 1);
        cache = replacement.get();
        attachment = std::move(replacement);
    }
    // A collider revision can change neighbours even when cloth bounds hold.
    const auto whole = rebuild ? buildChainBounds(context, states, chain, *cache) : (*cache)[0];
    const auto used = collectActiveGroups(context, states, profile, active, whole);
    const auto count = context.length(active);
    for (auto i = used + 1; i <= count; ++i)
        context.set(active, i, {});
    return {active, true};
}

Vec unit(Vec value, Vec fallback) {
    const auto length = std::sqrt(value.squared());
    return length > 1.e-7 ? value * (1 / length) : fallback;
}

Vec barNormal(Vec axis) {
    const auto reference = unit(axis, {0, 1, 0});
    const auto across = std::abs(reference.x) < .8 ? Vec{1, 0, 0} : Vec{0, 1, 0};
    return unit(reference.cross(across), {0, 0, 1});
}

double correctBarDepth(Context &context, Value hit, Vec normal, double depth, bool second, bool twisted) {
    const auto previous = second ? context.get(hit, "depth") : Value{};
    if (previous.truth()) {
        const auto last = fields(context, hit, "x", "y", "z");
        const auto ratio = depth * normal.dot(last) / previous.number();
        // Extrapolate shrinking errors while keeping the correction bounded.
        if (ratio > 0 && ratio < 1)
            depth = depth * (twisted ? .75 : 1.) / (1 - std::min(ratio, .75));
    } else {
        context.set(hit, "depth", depth);
        storeFields(context, hit, "x", "y", "z", normal);
    }
    if (!twisted)
        return depth;
    return second ? depth + std::min(.0005, .05 * depth) : depth * .75;
}

Row projectBar(Context &context, const Row &arguments) {
    const auto bar = arguments[0], frame = arguments[1];
    const bool second = arguments[2].truth(), twisted = arguments[3].truth();
    const auto translation = vector(context, frame);
    const auto orientation = vector(context, frame, 4);
    const Quat rotation{orientation.x, orientation.y, orientation.z, number(context, frame, 7)};
    const auto shape = context.get(bar, "shape");
    const auto origin = rotation.rotate(vector(context, shape, 3)) + translation;
    Vec axis;
    if (number(context, shape, 10) == 1)
        axis = rotation.rotate(vector(context, shape, 6)) + translation - origin;
    const auto axisSquared = axis.squared();
    const auto owner = context.get(bar, "state");
    double residual = 0;
    Vec ownerPosition;
    const auto count = context.length(bar);
    for (std::size_t i = 1; i <= count; ++i) {
        const auto hit = context.get(bar, i);
        if (!second)
            context.set(hit, "depth", {});
        const auto state = context.get(hit, "state");
        if (state == owner)
            continue;
        // Earlier hits can move a later receiver through shared endpoints.
        const auto position = vector(context, state);
        auto offset = position - origin;
        const auto t = axisSquared > 1.e-14 ? std::max(0., std::min(offset.dot(axis) / axisSquared, 1.)) : 0.;
        offset = offset - axis * t;
        const auto squared = offset.squared();
        const auto radius = number(context, hit, "radius");
        if (!(squared < radius * radius))
            continue;
        const auto distance = std::sqrt(squared);
        const auto depth = radius - distance;
        if (!(depth >= 1.e-6))
            continue;

        const auto normal = distance > 1.e-7 ? offset * (1 / distance) : barNormal(axis);
        const auto corrected = correctBarDepth(context, hit, normal, depth, second, twisted);
        const auto shift = normal * (corrected * .5);
        storeVector(context, state, position + shift);
        // Self hits are excluded, so the owner can be written after all receivers.
        if (residual == 0)
            ownerPosition = vector(context, owner);
        ownerPosition = ownerPosition - shift;
        context.set(context.get(hit, "chain"), "dirty", true);
        residual = std::max(residual, corrected);
    }
    if (residual > 0) {
        storeVector(context, owner, ownerPosition);
        context.set(context.get(bar, "owner"), "dirty", true);
    }
    return {residual};
}

void revise(Context &context, Value row) {
    const auto revision = context.get(row, "revision");
    if (revision.truth())
        context.set(row, "revision", revision.number() + 1);
}

Vec samplePosition(Context &context, Value row) {
    const auto first = vector(context, context.get(row, "a"));
    const auto next = vector(context, context.get(row, "b"));
    const auto sampled = first + (next - first) * number(context, row, "t");
    storeVector(context, row, sampled);
    return sampled;
}

void moveSample(Context &context, Value row, Vec delta) {
    const auto a = context.get(row, "a"), b = context.get(row, "b");
    const auto u = number(context, row, "u"), t = number(context, row, "t");
    storeVector(context, a, vector(context, a) + delta * u);
    storeVector(context, b, vector(context, b) + delta * t);
    if (u != 0)
        revise(context, a);
    revise(context, b);
}

Vec averageDisplacement(Context &context, Value states, Value joints, Value poses) {
    const auto count = context.length(states);
    Vec displacement;
    for (std::size_t i = 2; i <= count; ++i) {
        const auto particle = context.get(states, i);
        const auto joint = context.get(joints, i);
        const auto id = context.get(context.get(joint, 1), 1);
        const auto animated = context.get(poses, id);
        displacement = displacement + (vector(context, particle) - vector(context, animated));
    }
    return displacement * (1. / (static_cast<double>(count) - 1));
}

void translateChain(Context &context, Value states, Vec translation, double weight) {
    translation = translation * weight;
    const auto count = context.length(states);
    for (std::size_t i = 2; i <= count; ++i) {
        const auto row = context.get(states, i);
        storeVector(context, row, vector(context, row) + translation);
        revise(context, row);
    }
}

double projectTranslation(Context &context, Value link, Value poses, double strength, double limit) {
    const auto a = context.get(link, "a"), b = context.get(link, "b");
    const auto offsetB = averageDisplacement(context, b, context.get(link, "jb"), poses);
    const auto offsetA = averageDisplacement(context, a, context.get(link, "ja"), poses);
    const auto delta = offsetB - offsetA;
    const auto length = std::sqrt(delta.squared());
    if (length < 1.e-8)
        return 0;
    const auto translation = delta * std::min(strength, limit / length);
    translateChain(context, a, translation, number(context, link, "weightA"));
    translateChain(context, b, translation, number(context, link, "weightB"));
    return std::sqrt(translation.squared());
}

double projectEdge(Context &context, Value edge, double strength, double limit, bool segmentVisits) {
    const auto left = context.get(edge, 1), right = context.get(edge, 2);
    const auto inverseMass = context.get(edge, "inverseMass");
    const bool weighted = inverseMass.truth();
    const bool leftVirtual = weighted && context.get(left, "mass").truth();
    const bool rightVirtual = weighted && context.get(right, "mass").truth();
    // Earlier edges may already have changed a virtual row's endpoints.
    const auto leftPosition = leftVirtual ? samplePosition(context, left) : vector(context, left);
    const auto rightPosition = rightVirtual ? samplePosition(context, right) : vector(context, right);
    auto delta = rightPosition - leftPosition;
    const auto distance = std::sqrt(delta.squared());
    const auto low = number(context, edge, 9), high = number(context, edge, 10);
    if (!(distance < low || distance > high || limit < 0)) {
        if (segmentVisits) {
            if (context.get(edge, 7).truth())
                revise(context, left);
            if (context.get(edge, 8).truth())
                revise(context, right);
        }
        return 0;
    }

    auto correction = (distance - (distance < low ? low : high)) * strength;
    if (correction > limit)
        correction = limit;
    if (correction < -limit)
        correction = -limit;
    double inverseDistance = 1;
    if (distance > 1.e-7) {
        inverseDistance = 1 / distance;
    } else {
        const auto restLength = number(context, edge, "length");
        if (restLength > 1.e-7) {
            delta = fields(context, edge, "rx", "ry", "rz");
            inverseDistance = 1 / restLength;
        } else {
            delta = {1, 0, 0};
        }
    }
    const auto moveLeft = context.get(edge, 7).truth(), moveRight = context.get(edge, 8).truth();
    const auto amount = weighted ? correction * inverseMass.number() :
                                  (moveLeft && moveRight ? correction / 2 : correction);
    delta = (delta * inverseDistance) * amount;
    if (leftVirtual) {
        moveSample(context, left, delta);
    } else if (moveLeft) {
        storeVector(context, left, leftPosition + delta);
        revise(context, left);
    }
    if (rightVirtual) {
        moveSample(context, right, {-delta.x, -delta.y, -delta.z});
    } else if (moveRight) {
        const auto base = leftVirtual || (moveLeft && left == right) ? vector(context, right) : rightPosition;
        storeVector(context, right, base - delta);
        revise(context, right);
    }
    return correction < 0 ? -correction : correction;
}

Row linkProjection(Context &context, const Row &arguments) {
    const auto link = arguments[0], gain = arguments[2];
    const auto strength = gain.truth() ? gain.number() : number(context, link, "strength");
    const auto limit = number(context, link, "limit");
    const auto edges = context.get(link, "edges");
    if (!edges.truth())
        return {projectTranslation(context, link, arguments[1], strength, limit)};
    double residual = 0;
    const auto count = context.length(edges);
    const auto segmentVisits = context.get(link, "segmentVisits").truth();
    for (std::size_t i = 1; i <= count; ++i)
        residual = std::max(residual, projectEdge(context, context.get(edges, i), strength, limit, segmentVisits));
    return {residual};
}

} // namespace

void updateAnimatedEdge(Context &context, Value row, Value joint, Value parent, Value target) {
    const auto parentVersion = context.get(parent, "version"), targetVersion = context.get(target, "version");
    if (parentVersion.truth() && targetVersion.truth() &&
        context.get(row, "parentVersion") == parentVersion && context.get(row, "targetVersion") == targetVersion)
        return;
    context.set(row, "parentVersion", parentVersion);
    context.set(row, "targetVersion", targetVersion);

    const auto delta = vector(context, target) - vector(context, parent);
    const auto length = std::sqrt(delta.squared());
    context.set(row, "length", length);
    const auto direction = length >= 1.e-7 ? Vec{delta.x / length, delta.y / length, delta.z / length} : Vec{0, 0, 1};
    storeFields(context, row, "ux", "uy", "uz", direction);

    const bool hasHinge = context.get(joint, 11).truth();
    const bool hasReference = context.get(joint, 8).truth();
    auto reference = direction;
    if (hasHinge || hasReference) {
        const auto q = vector(context, parent, 4);
        const auto w = number(context, parent, 7);
        if (hasHinge)
            storeFields(context, row, "ax", "ay", "az", rotate(q, w, vector(context, joint, 14)));
        if (hasReference) {
            reference = rotate(q, w, vector(context, joint, 8));
            const auto squared = reference.squared();
            reference = squared < 1.e-14 ? direction : reference * (1 / std::sqrt(squared));
        }
    }
    storeFields(context, row, "rx", "ry", "rz", reference);
    if (hasReference && !hasHinge && !context.get(row, "ax").truth()) {
        const auto change = reference - direction;
        const auto error = std::abs(change.x) + std::abs(change.y) + std::abs(change.z);
        context.set(row, "freeDot", number(context, joint, 4) + 5 * error + 1.e-9);
    }
}

void installConstraintKernels(Context &context) {
    const auto broadphase = context.table();
    context.set(broadphase, "updateColliderBounds", context.function(updateColliderBounds));
    context.set(broadphase, "edgeFrame", context.function(edgeFrame));
    context.set(broadphase, "activeContacts", context.function(activeContacts));
    context.setGlobal("IASPalBroadphaseKernels", broadphase);
    context.setGlobal("IASPalProjectBar", context.function(projectBar));
    context.setGlobal("IASPalLinkProjection", context.function(linkProjection));
}

} // namespace ias::game::secondary
