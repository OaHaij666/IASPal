#include "secondary_chain.hpp"
#include "secondary_constraints.hpp"
#include "secondary_local_strip.hpp"

#include "../solver.h"
#include "secondary_value.hpp"

#include <algorithm>
#include <cmath>

namespace ias::game::secondary {
namespace {

constexpr double edgeEpsilon = 1e-7;
constexpr double edgeSquaredEpsilon = 1e-14;
constexpr double pi = 3.141592653589793238462643383279502884;

struct Fields {
    const char* x;
    const char* y;
    const char* z;
};

constexpr Fields referenceFields{"rx", "ry", "rz"};
constexpr Fields animatedFields{"ux", "uy", "uz"};
constexpr Fields historyFields{"fitX", "fitY", "fitZ"};
constexpr Fields velocityFields{"vx", "vy", "vz"};
constexpr Fields axisFields{"ax", "ay", "az"};
constexpr Fields requestFields{"requestX", "requestY", "requestZ"};

double numericIndex(Context& context, Value row, int key) {
    return context.get(row, key).number();
}

double numericField(Context& context, Value row, const char* key) {
    return context.get(row, key).number();
}

bool flag(Context& context, Value row, const char* key) {
    return context.get(row, key).truth();
}

bool indexFlag(Context& context, Value row, int key) {
    return context.get(row, key).truth();
}

int length(Context& context, Value row) {
    return row.isTable() || row.isString() ? static_cast<int>(context.length(row)) : 0;
}

int integer(Value value) {
    return static_cast<int>(value.number());
}

Value animation(Context& context, Value row) {
    const auto frame = context.get(row, "animation");
    return frame.truth() ? frame : row;
}

Vec indexedVector(Context& context, Value row, int first) {
    if (const auto* prefix = context.inlinePrefix(row, first + 2)) {
        const auto x = prefix[first - 1], y = prefix[first], z = prefix[first + 1];
        if (x.isNumber() && y.isNumber() && z.isNumber())
            return {x.number(), y.number(), z.number()};
    }
    return {numericIndex(context, row, first), numericIndex(context, row, first + 1),
            numericIndex(context, row, first + 2)};
}

Vec position(Context& context, Value row) {
    return indexedVector(context, row, 1);
}

Vec vector(Context& context, Value row, Fields names) {
    return {numericField(context, row, names.x), numericField(context, row, names.y),
            numericField(context, row, names.z)};
}

void setPosition(Context& context, Value row, Vec value, int first = 1) {
    if (first == 1) {
        context.writeNumericPrefix<3>(row, {value.x, value.y, value.z});
        return;
    }
    context.set(row, first, value.x);
    context.set(row, first + 1, value.y);
    context.set(row, first + 2, value.z);
}

void setVector(Context& context, Value row, Fields names, Vec value) {
    context.set(row, names.x, value.x);
    context.set(row, names.y, value.y);
    context.set(row, names.z, value.z);
}

void revise(Context& context, Value row) {
    context.set(row, "revision", numericField(context, row, "revision") + 1);
}

bool needsAnotherFit(Context& context, Value row, Vec current) {
    const auto priorX = context.get(row, "fitX");
    return !priorX.truth() ||
           std::abs(current.x - priorX.number()) + std::abs(current.y - numericField(context, row, "fitY")) +
               std::abs(current.z - numericField(context, row, "fitZ")) > edgeEpsilon;
}

double optionalNumber(Context& context, Value row, const char* name, double fallback) {
    const auto value = context.get(row, name);
    return value.truth() ? value.number() : fallback;
}

Quat rotation(Context& context, Value row) {
    const auto axis = indexedVector(context, row, 4);
    return {axis.x, axis.y, axis.z, numericIndex(context, row, 7)};
}

void setRotation(Context& context, Value row, Quat q) {
    setPosition(context, row, {q.x, q.y, q.z}, 4);
    context.set(row, 7, q.w);
}

int jointNode(Context& context, Value joint) {
    return integer(context.get(context.get(joint, 1), 1));
}

int nodeField(Context& context, Value row, const char* key = "node") {
    return integer(context.get(row, key));
}

Pose readPose(Context& context, Value poses, int node) {
    const auto row = context.get(poses, node);
    return {position(context, row), rotation(context, row)};
}

void writePose(Context& context, Value row, const Pose& pose) {
    context.writeNumericPrefix<7>(row, {pose.p.x, pose.p.y, pose.p.z, pose.q.x, pose.q.y, pose.q.z, pose.q.w});
}

void publishPose(Context& context, Value output, int node, Vec point, Quat turn, Quat source) {
    writePose(context, context.get(output, node), {point, turn * source});
}

void copyCoordinates(Context& context, Value from, Value to, int count, int first = 1) {
    for (int coordinate = 1; coordinate <= count; ++coordinate)
        context.set(to, first + coordinate - 1, context.get(from, coordinate));
}

Vec direction(Vec value, Vec fallback) {
    const double squared = value.squared();
    return squared < edgeSquaredEpsilon ? fallback : value * (1 / std::sqrt(squared));
}

Vec unit(Vec value, Vec fallback) {
    const double length = std::sqrt(value.squared());
    return length > edgeEpsilon ? value * (1 / length) : fallback;
}

Vec orthogonal(Vec value) {
    const Vec reference = std::abs(value.x) < .8 ? Vec{1, 0, 0} : Vec{0, 1, 0};
    return unit(value.cross(reference), {0, 0, 1});
}

Vec planar(Vec value, Vec normal) {
    return value - normal * value.dot(normal);
}

double clamp(double value, double lower, double upper) {
    return std::max(lower, std::min(value, upper));
}

Quat swing(Vec animated, Vec fitted) {
    const double w = 1 + animated.x*fitted.x + animated.y*fitted.y + animated.z*fitted.z;
    if (w < 1e-7) {
        const Vec perpendicular = std::abs(animated.x) < .8 ?
            Vec{0, animated.z, -animated.y} : Vec{-animated.z, 0, animated.x};
        const Vec axis = direction(perpendicular, {0, 0, 1});
        return {axis.x, axis.y, axis.z, 0};
    }
    const Vec cross = animated.cross(fitted);
    const double inverse = 1 / std::sqrt(cross.squared() + w*w);
    return {cross.x*inverse, cross.y*inverse, cross.z*inverse, w*inverse};
}

Vec bentReference(Vec animated, Vec fitted, Vec reference) {
    const double w = 1 + animated.x*fitted.x + animated.y*fitted.y + animated.z*fitted.z;
    if (w < 1e-7) return swing(animated, fitted).rotate(reference);
    // Both terms in the swing product share the same squared quaternion norm.
    const Vec axis = animated.cross(fitted);
    const Vec across = axis.cross(reference);
    const double scale = 2 / (axis.squared() + w*w);
    return {reference.x + scale*(w*across.x + axis.y*across.z - axis.z*across.y),
            reference.y + scale*(w*across.y + axis.z*across.x - axis.x*across.z),
            reference.z + scale*(w*across.z + axis.x*across.y - axis.y*across.x)};
}

Vec limitCone(Vec reference, Vec fitted, double dot, double cosine, double sine) {
    if (dot < -1) dot = -1;
    else if (dot > 1) dot = 1;
    const Vec tangent = fitted - reference*dot;
    const double squared = tangent.squared();
    if (squared < edgeSquaredEpsilon) return reference;
    return reference*cosine + (tangent * (1 / std::sqrt(squared)))*sine;
}

Vec coneDirection(Vec reference, Vec fitted, double dot, double cosine, double sine) {
    if (cosine == 1 && sine == 0) return reference;
    return limitCone(reference, fitted, dot, cosine, sine);
}

Vec orientedLimit(Context& context, Value joint, Vec desired, Vec candidate, Vec axis) {
    const bool hinge = context.get(joint, 11) == Value("HINGE");
    axis = unit(axis, {1, 0, 0});
    if (hinge) {
        desired = unit(planar(desired, axis), orthogonal(axis));
        candidate = unit(planar(candidate, axis), desired);
        const double limit = numericIndex(context, joint, 12);
        const double angle = clamp(std::atan2(axis.dot(desired.cross(candidate)), desired.dot(candidate)),
                                   -limit, limit);
        return desired*std::cos(angle) + axis.cross(desired)*std::sin(angle);
    }

    const double cosine = clamp(desired.dot(candidate), -1, 1);
    const Vec tangent = unit(planar(axis, desired), orthogonal(desired));
    const Vec radial = unit(planar(candidate, desired), tangent);
    const double directions[]{radial.dot(tangent), radial.dot(desired.cross(tangent))};
    double denominator = 0;
    for (int i = 0; i < 2; ++i) {
        if (std::abs(directions[i]) <= 1e-6) continue;
        const double limit = numericIndex(context, joint, 12 + i);
        if (limit <= 1e-6) return desired;
        denominator += std::pow(directions[i] / limit, 2);
    }
    const double limit = denominator > 0 ? std::min(pi, 1 / std::sqrt(denominator)) : pi;
    if (std::acos(cosine) <= limit) return candidate;
    return desired*std::cos(limit) + radial*std::sin(limit);
}

void setAxis(Context& context, Value row, Vec axis) {
    auto target = context.get(row, "axis");
    if (!target.truth()) {
        target = context.table();
        context.set(row, "axis", target);
    }
    setPosition(context, target, axis);
}

Row fitChain(Context& context, const Row& args) {
    const auto chain = args[0];
    const auto states = args[1];
    const int first = integer(args[2]);
    const bool check = args[3].truth();
    const bool bent = flag(context, chain, "bend");
    const bool keepHistory = flag(context, states, "keepFitHistory");
    bool lengthsOnly = flag(context, states, "lengthProjection");
    const auto joints = context.get(chain, "j");
    Vec parent = position(context, context.get(states, first - 1));
    Vec previousDirection;
    double previousLength = 0;
    bool unchanged = check;
    const auto count = length(context, states);
    for (int n = first; n <= count; ++n) {
        const auto row = context.get(states, n);
        const auto frame = animation(context, row);
        const Vec before = position(context, row);
        Vec candidate = before - parent;
        const double squared = candidate.squared();
        const double span = numericField(context, frame, "length");
        if (squared < edgeSquaredEpsilon) lengthsOnly = false;
        if (lengthsOnly || squared >= edgeSquaredEpsilon)
            candidate = candidate * (1 / std::sqrt(squared));
        if (!lengthsOnly) {
            const auto joint = context.get(joints, n);
            const double cosine = numericIndex(context, joint, 4);
            const auto axisX = context.get(frame, "ax");
            const bool hasAxis = axisX.truth();
            if (squared < edgeSquaredEpsilon || hasAxis || cosine > -1) {
                Vec reference = vector(context, frame, referenceFields);
                Quat turn;
                if (bent && n > 2) {
                    const auto parentRow = context.get(states, n - 1);
                    const Vec animated = vector(context, animation(context, parentRow), animatedFields);
                    if (n == first) {
                        const Vec grandparent = position(context, context.get(states, n - 2));
                        previousDirection = direction(parent - grandparent, animated);
                    } else if (previousLength < edgeEpsilon) previousDirection = animated;
                    if (hasAxis) {
                        turn = swing(animated, previousDirection);
                        reference = turn.rotate(reference);
                    } else reference = bentReference(animated, previousDirection, reference);
                }
                if (squared < edgeSquaredEpsilon) candidate = reference;
                if (hasAxis) {
                    Vec axis{axisX.number(), numericField(context, frame, "ay"), numericField(context, frame, "az")};
                    if (bent && n > 2) axis = turn.rotate(axis);
                    setAxis(context, row, axis);
                    candidate = orientedLimit(context, joint, reference, candidate, axis);
                } else {
                    const double dot = reference.dot(candidate);
                    if (dot < cosine && cosine > -1)
                        candidate = coneDirection(reference, candidate, dot, cosine, numericIndex(context, joint, 5));
                }
            }
        }
        parent = parent + candidate * span;
        if (!(before == parent)) revise(context, row);
        if (unchanged && (!lengthsOnly || keepHistory) && needsAnotherFit(context, row, parent)) unchanged = false;
        setPosition(context, row, parent);
        if (keepHistory) setVector(context, row, historyFields, parent);
        previousDirection = candidate;
        previousLength = span;
    }
    return {args[3].isNil() ? Value{} : Value(check && !unchanged)};
}

Row fitContactCone(Context& context, const Row& args) {
    const auto chain = args[0];
    const auto states = args[1];
    const int n = integer(args[2]);
    const Vec normal{args[3].number(), args[4].number(), args[5].number()};
    const auto joint = context.get(context.get(chain, "j"), n);
    const double cosine = numericIndex(context, joint, 4);
    if (cosine <= -1) return {};
    const auto parent = context.get(states, n - 1);
    const auto child = context.get(states, n);
    const auto frame = animation(context, child);
    const double span = numericField(context, frame, "length");
    if (span < edgeEpsilon || flag(context, frame, "ax")) return {};

    const Vec anchor = position(context, parent);
    Vec reference = vector(context, frame, referenceFields);
    if (flag(context, chain, "bend") && n > 2) {
        const Vec grandparent = position(context, context.get(states, n - 2));
        const Vec animated = vector(context, animation(context, parent), animatedFields);
        reference = bentReference(animated, direction(anchor - grandparent, animated), reference);
    }
    const Vec edge = position(context, child) - anchor;
    const Vec fitted{edge.x / span, edge.y / span, edge.z / span};
    const double dot = fitted.dot(reference);
    if (dot >= cosine) return {};

    const double sine = numericIndex(context, joint, 5);
    const double height = fitted.dot(normal);
    Vec rim = coneDirection(reference, fitted, dot, cosine, sine);
    const double c = reference.dot(normal);
    const double squared = 1 - c*c;
    if (rim.dot(normal) < height && squared > 1e-12) {
        const double perp = 1 / std::sqrt(squared);
        const Vec basis = (normal - reference*c)*perp;
        const double along = std::min(sine, std::max(-sine, (height - c*cosine)*perp));
        double side = std::sqrt(std::max(0., sine*sine - along*along));
        const Vec across = reference.cross(basis);
        if (fitted.dot(across) < 0) side = -side;
        rim = reference*cosine + basis*along + across*side;
    }
    setPosition(context, child, anchor + rim*span);
    return {};
}

void publishChainFallback(Context& context, Value chain, Value states, Value poses, Value output) {
    const auto joints = context.get(chain, "j");
    const bool rootSwing = flag(context, chain, "root_swing");
    const auto count = length(context, states);
    for (int n = rootSwing ? 1 : 2; n <= count; ++n) {
        const auto joint = context.get(joints, n);
        const auto ids = context.get(joint, 1);
        const auto node = jointNode(context, joint);
        const Vec point = position(context, context.get(states, n));
        const Pose target = readPose(context, poses, node);
        Quat turn;
        const int neighbor = n < count ? n + 1 : rootSwing ? n - 1 : 0;
        if (neighbor != 0) {
            const auto next = jointNode(context, context.get(joints, neighbor));
            const Vec current = position(context, context.get(states, neighbor));
            const Vec reference = direction(readPose(context, poses, next).p - target.p, {0, 0, 1});
            turn = swing(reference, direction(current - point, reference));
        }
        const auto aliases = length(context, ids);
        for (int i = 1; i <= aliases; ++i) {
            const auto alias = integer(context.get(ids, i));
            const Pose source = readPose(context, poses, alias);
            publishPose(context, output, alias, source.p + point - target.p, turn, source.q);
        }
    }
}

Vec fitOrdinaryCone(Context& context, Value joint, Vec point, Vec parent, Vec reference, double span) {
    Vec candidate = direction(point - parent, reference);
    const double cosine = numericIndex(context, joint, 4);
    if (cosine > -1) {
        const double dot = reference.dot(candidate);
        if (dot < cosine || cosine > 1)
            candidate = limitCone(reference, candidate, dot, cosine, numericIndex(context, joint, 5));
    }
    return parent + candidate * span;
}

struct MotionWeights {
    double damping, spring, retain, acceleration;
};

MotionWeights motionWeights(Context& context, Value joint, double ratio, double lastRatio, bool fractional) {
    const double damping = numericIndex(context, joint, 3);
    const double spring = numericIndex(context, joint, 2);
    MotionWeights weights{damping, spring, 1 - damping, 1};
    if (fractional) {
        weights.acceleration = ratio * ratio;
        weights.damping = 1 - std::pow(clamp(weights.retain, 0, 1), ratio);
        weights.retain = (1 - weights.damping) * std::min(2., ratio / lastRatio);
        weights.spring = 1 - std::pow(clamp(1 - spring, 0, 1), weights.acceleration);
    }
    return weights;
}

Vec velocity(Context& context, Value row, Vec current, Vec target, Vec force, MotionWeights weights) {
    const Vec old = indexedVector(context, row, 4);
    const Vec last = indexedVector(context, row, 7);
    return current + (current - old) * weights.retain + (target - last) * weights.damping +
           force * weights.acceleration;
}

Row displaySaveMounts(Context& context, const Row& args) {
    const auto order = context.get(args[0], "order");
    const auto chains = context.get(args[0], "chains");
    const auto count = length(context, order);
    for (int i = 1; i <= count; ++i) {
        const auto attach = context.get(context.get(order, i), "attach");
        if (attach.truth()) {
            const auto source = context.get(args[1], attach);
            const auto target = context.get(context.get(chains, i), "attachSample");
            copyCoordinates(context, source, target, 7);
        }
    }
    return {};
}

Row displayReframe(Context& context, const Row& args) {
    const auto joints = context.get(args[0], "j");
    const auto source = context.get(args[1], "attachSample");
    const auto destination = readPose(context, args[2], nodeField(context, args[0], "attach"));
    const auto origin = position(context, source);
    const Quat delta = destination.q * rotation(context, source).inverse();
    setRotation(context, context.get(args[1], "delta"), delta);
    const auto count = length(context, joints);
    for (int i = flag(context, args[0], "root_swing") ? 1 : 2; i <= count; ++i) {
        const auto node = jointNode(context, context.get(joints, i));
        const auto shown = context.get(args[2], node);
        const Vec adjusted = destination.p + delta.rotate(position(context, shown) - origin);
        setPosition(context, shown, adjusted);
        if (indexFlag(context, shown, 4)) setRotation(context, shown, delta * rotation(context, shown));
    }
    return {};
}

Row displaySeed(Context& context, const Row& args) {
    const auto chain = args[0];
    const auto states = args[1];
    const auto targets = args[2];
    const auto output = args[3];
    const auto fixed = args[4];
    const bool reset = args[5].truth();
    const double bias = args[6].number();
    const bool attached = flag(context, chain, "attach");
    const auto joints = context.get(chain, "j");
    const auto count = length(context, joints);
    int parent = 0;
    for (int i = 1; i <= count; ++i) {
        const auto row = context.get(states, i);
        const auto joint = context.get(joints, i);
        const auto node = jointNode(context, joint);
        copyCoordinates(context, row, context.get(row, "before"), 3);
        auto shown = context.get(output, node);
        if (!shown.truth()) shown = context.get(targets, node);
        const auto request = position(context, shown);
        Vec point = request;
        if (i > 1 && !reset && flag(context, row, requestFields.x)) {
            const Vec offset = position(context, row) - vector(context, row, requestFields);
            point = point + Vec{offset.x / 3, offset.y / 3, offset.z / 3};
        }
        if (i > 1 && bias > 0) {
            double weight = bias * static_cast<double>(i - 1);
            if (i == count) weight *= .5;
            const Vec goal = position(context, context.get(targets, node));
            point = point + (goal - point) * weight;
        }
        setPosition(context, row, point);
        setVector(context, row, requestFields, request);
        if (i > 1 && !reset) {
            const auto sampledEdge = attached ? Value(false) : fixed.truth() ? context.get(fixed, i) : fixed;
            context.set(row, "animation", sampledEdge);
            if (!sampledEdge.truth()) {
                const auto start = context.get(targets, parent);
                const auto end = context.get(targets, node);
                updateAnimatedEdge(context, row, joint, start, end);
            }
        }
        parent = node;
    }
    return {};
}

Value garmentJoint(Context& context, Value garment, int node, bool parent) {
    return context.invoke(context.get(garment, "joint"), {node, parent})[0];
}

Value contactTarget(Context& context, Value targets, Value garment, int node, bool parent) {
    if (garment.truth()) {
        const auto row = garmentJoint(context, garment, node, parent);
        if (row.truth()) return row;
    }
    return context.get(targets, node);
}

Vec predictContact(Context& context, Value row, Value joint, Vec before, Vec target,
                   Vec parent, Vec bendOrigin, Vec force, bool bent, bool turned,
                   double ratio, bool fractional, Quat& basis, bool hasNext) {
    const double span = numericField(context, row, "length");
    const Vec animated = vector(context, row, animatedFields);
    Vec reference = animated;
    double spring = numericIndex(context, joint, 2);
    double damping = numericIndex(context, joint, 3);
    double retain = 1 - damping;
    if (fractional) {
        retain = std::pow(clamp(retain, 0, 1), ratio);
        damping = 1 - retain;
        retain *= ratio;
        const double base = clamp(1 - spring, 0, 1);
        const double exponent = ratio * ratio;
        spring = 1 - (exponent == 2 ? base * base : std::pow(base, exponent));
    }
    const auto predicted = before + vector(context, row, velocityFields) * retain +
        (target - indexedVector(context, row, 7)) * damping + force;
    Vec goal = target;
    if (bent) {
        if (turned) reference = basis.rotate(animated);
        goal = bendOrigin + reference * span;
    }
    Vec candidate = predicted + (goal - predicted) * spring - parent;
    const double squared = candidate.squared();
    if (squared >= edgeSquaredEpsilon) candidate = candidate * (1 / std::sqrt(squared));
    // The animated axis alone can prove separation from the authored cone.
    const auto freeDot = optionalNumber(context, row, "freeDot", 2);
    const bool clear = squared >= edgeSquaredEpsilon && reference.dot(candidate) > freeDot;
    if (!clear) {
        const bool hasAxis = flag(context, row, "ax");
        const double cosine = numericIndex(context, joint, 4);
        if (squared < edgeSquaredEpsilon || hasAxis || cosine > -1) {
            if (indexFlag(context, joint, 8)) {
                reference = vector(context, row, referenceFields);
                if (turned) reference = basis.rotate(reference);
            }
            if (squared < edgeSquaredEpsilon) candidate = reference;
            if (hasAxis) {
                Vec axis = vector(context, row, axisFields);
                if (turned) axis = basis.rotate(axis);
                setAxis(context, row, axis);
                candidate = orientedLimit(context, joint, reference, candidate, axis);
            } else {
                const double dot = reference.dot(candidate);
                if (dot < cosine && cosine > -1)
                    candidate = coneDirection(reference, candidate, dot, cosine, numericIndex(context, joint, 5));
            }
        }
    }
    const Vec fitted = parent + candidate * span;
    Vec speed = fitted - before;
    if (fractional) speed = {speed.x / ratio, speed.y / ratio, speed.z / ratio};
    setVector(context, row, velocityFields, speed);
    if (bent && hasNext) basis = swing(animated, span < edgeEpsilon ? animated : candidate);
    return fitted;
}

void publishContactParent(Context& context, Value garment, Value parent, Vec fitted, Vec animated, Value target) {
    auto actual = context.get(parent, "provisional");
    if (!actual.truth()) {
        actual = context.table();
        context.set(parent, "provisional", actual);
    }
    const Vec point = position(context, parent);
    const Quat turn = swing(animated, direction(fitted - point, animated));
    writePose(context, actual, {point, turn * rotation(context, target)});
    context.invoke(context.get(garment, "publish"), {nodeField(context, parent), actual});
}

Row integrateContact(Context& context, const Row& args) {
    const auto chain = args[0];
    const auto states = args[1];
    const auto targets = args[2];
    const auto output = args[3];
    const bool reset = args[4].truth();
    const auto garment = args[5];
    const bool bent = flag(context, chain, "bend");
    const bool rootSwing = flag(context, chain, "root_swing");
    const auto joints = context.get(chain, "j");
    const auto root = context.get(states, 1);
    const auto rootId = nodeField(context, root);
    auto previousTarget = contactTarget(context, targets, garment, rootId, true);
    copyCoordinates(context, root, context.get(root, "before"), 3);
    const Vec rootBefore = bent && !reset ? position(context, root) : Vec{};
    Vec rootPoint = position(context, previousTarget);
    setPosition(context, root, rootPoint, 7);
    if (!reset && !rootSwing) {
        const auto pinned = context.get(output, rootId);
        if (pinned.truth() && indexFlag(context, pinned, 1)) rootPoint = position(context, pinned);
    }
    setPosition(context, root, rootPoint);
    setVector(context, root, historyFields, rootPoint);
    setVector(context, root, velocityFields, {});
    Vec previousOld = rootBefore;
    Vec fitted = rootPoint;
    const bool fractional = flag(context, states, "timeRatio");
    const auto ratio = fractional ? numericField(context, states, "timeRatio") : 1;
    Vec force = position(context, context.get(chain, "force"));
    if (fractional) force = force * (ratio * ratio);
    Quat basis;
    const auto last = length(context, joints);
    for (int n = 2; n <= last; ++n) {
        const auto row = context.get(states, n);
        const auto joint = context.get(joints, n);
        const auto node = nodeField(context, row);
        if (garment.truth() && n > 2) {
            const auto parent = nodeField(context, context.get(states, n - 1));
            previousTarget = garmentJoint(context, garment, parent, true);
        }
        const auto target = contactTarget(context, targets, garment, node, false);
        updateAnimatedEdge(context, row, joint, previousTarget, target);
        const Vec targetPoint = position(context, target);
        copyCoordinates(context, row, context.get(row, "before"), 3);
        if (reset) {
            fitted = targetPoint;
            setVector(context, row, velocityFields, {});
        } else {
            const Vec before = position(context, row);
            fitted = predictContact(context, row, joint, before, targetPoint, fitted,
                previousOld + rootPoint - rootBefore, force, bent, bent && n > 2,
                ratio, fractional, basis, n < last);
            previousOld = before;
        }
        setPosition(context, row, fitted);
        setVector(context, row, historyFields, fitted);
        setPosition(context, row, targetPoint, 7);
        if (garment.truth() && (n > 2 || rootSwing)) {
            const auto parent = context.get(states, n - 1);
            publishContactParent(context, garment, parent, fitted, vector(context, row, animatedFields), previousTarget);
        }
        previousTarget = target;
    }
    if (garment.truth()) garmentJoint(context, garment, nodeField(context, context.get(states, last)), true);
    return {};
}

Value ordinaryBranch(Context& context, Value chain, Value joints, Value input, Value output) {
    const auto attach = nodeField(context, chain, "attach");
    const auto source = readPose(context, input, attach);
    const auto destination = readPose(context, output, attach);
    const auto change = destination.q * source.q.inverse();
    const auto branch = context.table();
    const auto count = length(context, joints);
    for (int n = 1; n <= count; ++n) {
        const auto ids = context.get(context.get(joints, n), 1);
        const auto size = length(context, ids);
        for (int i = 1; i <= size; ++i) {
            const auto node = integer(context.get(ids, i));
            const auto pose = readPose(context, input, node);
            const auto row = context.table();
            writePose(context, row, {destination.p + change.rotate(pose.p - source.p), change * pose.q});
            context.set(branch, node, row);
        }
    }
    return branch;
}

Vec projectOrdinaryContacts(Context& context, Value contacts, Value colliders, Vec point, Vec fallback, double width) {
    const auto count = length(context, contacts);
    for (int i = 1; i <= count; ++i) {
        const auto collider = context.get(colliders, context.get(contacts, i));
        auto delta = point - position(context, collider);
        const auto axis = indexedVector(context, collider, 4);
        const double radius = numericIndex(context, collider, 8);
        if (numericIndex(context, collider, 9) == 2) {
            const auto push = width + radius - delta.dot(axis);
            if (push > 0) point = point + axis * push;
        } else {
            const double t = std::max(0., std::min(1., delta.dot(axis) * numericIndex(context, collider, 7)));
            delta = delta - axis * t;
            const double squared = delta.squared();
            const bool inside = flag(context, collider, "inside");
            const double reach = inside ? std::max(0., radius - width) : width + radius;
            if (inside ? squared > reach * reach : squared < reach * reach)
                point = point - delta + direction(delta, fallback) * reach;
        }
    }
    return point;
}

Row integrateOrdinary(Context& context, const Row& args) {
    const auto chain = args[0];
    const auto states = args[1];
    const auto colliders = args[2];
    const auto input = args[3];
    const auto output = args[4];
    const bool reset = args[5].truth();
    const bool project = args[6].truth();
    const bool defer = args[7].truth();
    const bool rootSwing = flag(context, chain, "root_swing");
    const bool bent = flag(context, chain, "bend");
    const auto joints = context.get(chain, "j");
    const auto count = length(context, joints);
    const auto poses = flag(context, chain, "attach") ? ordinaryBranch(context, chain, joints, input, output) : input;
    if (!project) {
        for (int n = 1; n <= count; ++n) {
            const auto row = context.get(states, n);
            copyCoordinates(context, row, row, 3, 11);
        }
    }
    const auto basisRow = context.get(states, "basis");
    Quat basis;
    setRotation(context, basisRow, basis);
    const Vec force = !project && !reset ? position(context, context.get(chain, "force")) : Vec{};
    Pose previous;
    Vec parent;
    Vec rootBefore, rootPoint, previousOld;
    for (int n = 1; n <= count; ++n) {
        const auto row = context.get(states, n);
        const auto joint = context.get(joints, n);
        const auto node = jointNode(context, joint);
        const Pose target = readPose(context, poses, node);
        if (n == 1 || reset) {
            parent = target.p;
            if (n == 1 && !reset) {
                if (!rootSwing) {
                    const auto pinned = context.get(output, node);
                    if (pinned.truth() && indexFlag(context, pinned, 1)) parent = position(context, pinned);
                }
                if (bent && !project) rootBefore = previousOld = indexedVector(context, row, 11);
                rootPoint = parent;
            }
            setPosition(context, row, parent);
            setPosition(context, row, parent, 4);
        } else {
            const Vec offset = target.p - previous.p;
            const double span = std::sqrt(offset.squared());
            const auto animated = direction(offset, {0, 0, 1});
            Vec reference = basis.rotate(animated);
            const Vec current = position(context, row);
            Vec point = current;
            if (!project) {
                const auto weights = motionWeights(context, joint, 1, 1, false);
                point = current + (current - indexedVector(context, row, 4)) * weights.retain +
                    (target.p - indexedVector(context, row, 7)) * weights.damping + force;
                const Vec goal = bent ? previousOld + rootPoint - rootBefore + reference * span : target.p;
                point = point + (goal - point) * weights.spring;
                previousOld = current;
            }
            if (indexFlag(context, joint, 8))
                reference = direction(basis.rotate(previous.q.rotate(indexedVector(context, joint, 8))), animated);
            const bool hasAxis = indexFlag(context, joint, 11);
            const Vec axis = hasAxis ? basis.rotate(previous.q.rotate(indexedVector(context, joint, 14))) : Vec{};
            const auto constrain = [&](Vec sample) {
                if (!hasAxis) return fitOrdinaryCone(context, joint, sample, parent, reference, span);
                const auto fitted = orientedLimit(context, joint, reference, direction(sample - parent, reference), axis);
                return parent + fitted * span;
            };
            point = constrain(point);
            const auto contacts = context.get(joint, 7);
            if (length(context, contacts) > 0) {
                const auto width = numericIndex(context, joint, 6);
                for (int iteration = 0; iteration < 8; ++iteration) {
                    const auto pushed = projectOrdinaryContacts(context, contacts, colliders, point, reference, width);
                    const auto delta = pushed - point;
                    if (std::abs(delta.x) + std::abs(delta.y) + std::abs(delta.z) < 1.e-6) break;
                    const auto fitted = constrain(pushed);
                    if (fitted == point) break;
                    point = fitted;
                }
            }
            if (!project) setPosition(context, row, current, 4);
            setPosition(context, row, point);
            if (bent && n < count) {
                basis = swing(animated, direction(point - parent, animated));
                setRotation(context, basisRow, basis);
            }
            parent = point;
        }
        setPosition(context, row, target.p, 7);
        previous = target;
    }
    if (!defer) publishChainFallback(context, chain, states, poses, output);
    return {};
}

bool samePose(Context& context, Value row, Value source) {
    for (int i = 1; i <= 7; ++i)
        if (context.get(row, i) != context.get(source, i)) return false;
    return true;
}

Value attachedPoses(Context& context, Value rows, Value input, Value output, int attach, bool project) {
    const auto src = readPose(context, input, attach);
    const auto destination = context.get(output, attach);
    const auto mount = context.get(rows, "mount");
    const auto branch = context.get(rows, "branch");
    if (project && samePose(context, mount, destination)) return branch;
    const Pose dst{position(context, destination), rotation(context, destination)};
    const Quat delta = dst.q * src.q.inverse();
    setRotation(context, context.get(rows, "delta"), delta);
    for (const auto& [node, row] : context.pairs(branch)) {
        const Pose source = readPose(context, input, integer(node));
        writePose(context, row, {dst.p + delta.rotate(source.p - src.p), delta * source.q});
    }
    copyCoordinates(context, destination, mount, 7);
    return branch;
}

struct Hinge {
    Vec axis, reference, tangent;
};

Hinge setHinge(Context& context, Value row, Vec axis, Vec reference) {
    double span = std::sqrt(axis.squared());
    axis = span <= edgeEpsilon ? Vec{1, 0, 0} : axis * (1 / span);
    Vec along = planar(reference, axis);
    span = std::sqrt(along.squared());
    if (span <= edgeEpsilon) {
        along = std::abs(axis.x) < .8 ? Vec{0, axis.z, -axis.y} : Vec{-axis.z, 0, axis.x};
        span = std::sqrt(along.squared());
    }
    along = along * (1 / span);
    const Vec tangent = axis.cross(along);
    setVector(context, row, {"x", "y", "z"}, axis);
    setVector(context, row, {"a", "b", "c"}, along);
    setVector(context, row, {"u", "v", "w"}, tangent);
    return {axis, along, tangent};
}

Vec fitHinge(const Hinge& hinge, Vec candidate, double limit) {
    Vec radial = planar(candidate, hinge.axis);
    const double span = std::sqrt(radial.squared());
    if (span <= edgeEpsilon) return hinge.reference;
    radial = radial * (1 / span);
    const double angle = clamp(std::atan2(hinge.axis.dot(hinge.reference.cross(radial)),
                                          hinge.reference.dot(radial)), -limit, limit);
    return hinge.reference * std::cos(angle) + hinge.tangent * std::sin(angle);
}

bool hasContacts(Context& context, Value row) {
    return length(context, context.get(row, "contacts")) > 0;
}

Vec stripAxis(Context& context, Value rows, int n, Value row, Value rigid, bool bent) {
    const Vec rest = vector(context, row, animatedFields);
    Vec reference{optionalNumber(context, row, "rx", rest.x), optionalNumber(context, row, "ry", rest.y),
                  optionalNumber(context, row, "rz", rest.z)};
    if (n > 2 && bent) {
        const auto previous = context.get(rows, n - 1);
        const auto grandparent = context.get(rows, n - 2);
        const Vec animated = vector(context, previous, animatedFields);
        const Vec fitted = direction(position(context, previous) - position(context, grandparent), animated);
        const Quat turn = swing(animated, fitted);
        setRotation(context, rigid, turn);
        reference = turn.rotate(reference);
    }
    return direction(reference, rest);
}

Row fitStrip(Context& context, const Row& args) {
    const auto rows = args[0];
    const auto budget = integer(args[2]);
    const auto chain = context.get(rows, "chain");
    const bool bent = flag(context, chain, "bend");
    const auto rigid = context.get(args[1], "rigid");
    const auto count = length(context, rows);
    Vec parent;
    for (int n = 2; n <= count; ++n) {
        const auto row = context.get(rows, n);
        const auto joint = context.get(row, "joint");
        const double cosine = numericIndex(context, joint, 4);
        const double span = numericField(context, row, "len");
        const Vec offset = position(context, row) - parent;
        const double squared = offset.squared();
        const bool hasConstraint = squared < edgeSquaredEpsilon || cosine > -1;
        Vec projected, reference;
        if (hasConstraint) {
            reference = stripAxis(context, rows, n, row, rigid, bent);
            Vec fitted = direction(offset, reference);
            const double dot = reference.dot(fitted);
            if (cosine > -1 && (dot < cosine || cosine > 1))
                fitted = limitCone(reference, fitted, dot, cosine, numericIndex(context, joint, 5));
            projected = parent + fitted * span;
        } else {
            projected = parent + offset * (span / std::sqrt(squared));
        }
        if (hasContacts(context, row)) {
            if (!hasConstraint) reference = vector(context, row, animatedFields);
            projected = projectStaticContacts(context, row, projected, parent, reference, budget);
        }
        setPosition(context, row, projected);
        parent = projected;
    }
    return {};
}

Row fitSwing(Context& context, const Row& args) {
    const auto rows = args[0];
    const auto poses = args[1];
    const bool predict = args[2].truth();
    const auto output = args[3];
    const bool independent = flag(context, rows, "independent");
    const auto chain = context.get(rows, "chain");
    const auto states = context.get(rows, "states");
    const auto rigid = context.get(rows, "rotation");
    const bool bent = flag(context, chain, "bend");
    const bool fractional = predict && (flag(context, states, "timeRatio") || flag(context, states, "lastRatio"));
    const double ratio = fractional ? optionalNumber(context, states, "timeRatio", 1) : 1;
    const double lastRatio = fractional ? optionalNumber(context, states, "lastRatio", 1) : 1;
    const Vec force = predict ? position(context, context.get(chain, "force")) : Vec{};
    const auto root = context.get(states, 1);
    int parentId = nodeField(context, root);
    Pose previous = readPose(context, poses, parentId);
    const Vec rootPoint = previous.p;
    const Vec oldRoot = position(context, root);
    Vec parent = rootPoint;
    Vec previousParticle = oldRoot;
    setPosition(context, root, parent);
    if (independent) setPosition(context, context.get(rows, 1), parent);
    Quat turn;
    setRotation(context, rigid, turn);
    const auto count = length(context, states);
    for (int n = 2; n <= count; ++n) {
        const auto row = context.get(states, n);
        const auto joint = context.get(row, "joint");
        const auto node = nodeField(context, row);
        const Pose target = readPose(context, poses, node);
        const Vec current = position(context, row);
        Vec point = current;
        Vec animated;
        double span;
        if (predict) {
            const Vec offset = target.p - previous.p;
            const double squared = offset.squared();
            span = std::sqrt(squared);
            animated = squared < edgeSquaredEpsilon ? Vec{0, 0, 1} : offset * (1 / span);
            context.set(row, "len", span);
            setVector(context, row, animatedFields, animated);
            if (indexFlag(context, joint, 8))
                setVector(context, row, referenceFields, previous.q.rotate(indexedVector(context, joint, 8)));
            const auto weights = motionWeights(context, joint, ratio, lastRatio, fractional);
            point = velocity(context, row, current, target.p, force, weights);
            setPosition(context, row, current, 4);
            setPosition(context, row, target.p, 7);
            Vec goal = target.p;
            if (bent) {
                const Vec reference = n > 2 ? turn.rotate(animated) : animated;
                goal = previousParticle + rootPoint - oldRoot + reference * span;
                previousParticle = current;
            }
            point = point + (goal - point) * weights.spring;
        } else {
            animated = vector(context, row, animatedFields);
            span = numericField(context, row, "len");
        }
        Vec reference = animated;
        if (!flag(context, row, "rx")) {
            if (n > 2 && bent) reference = turn.rotate(reference);
        } else {
            reference = vector(context, row, referenceFields);
            if (n > 2 && bent) reference = direction(turn.rotate(reference), animated);
            else if (predict) {
                reference = direction(reference, animated);
                setVector(context, row, referenceFields, reference);
            }
        }
        point = fitOrdinaryCone(context, joint, point, parent, reference, span);
        if (hasContacts(context, row))
            point = projectStaticContacts(context, row, point, parent, reference, 8);
        setPosition(context, row, point);
        if (independent) setPosition(context, context.get(rows, n), point);
        if (output.truth() || (bent && n < count)) {
            const Quat swingTo = swing(animated, direction(point - parent, animated));
            if (bent) {
                turn = swingTo;
                setRotation(context, rigid, turn);
            }
            if (output.truth()) {
                publishPose(context, output, parentId, parent, swingTo, previous.q);
                if (n == count) {
                    if (swingTo.w == 0 || span < edgeEpsilon)
                        publishChainFallback(context, chain, states, poses, output);
                    else publishPose(context, output, node, point, swingTo, target.q);
                }
            }
        }
        previous = target;
        parentId = node;
        parent = point;
    }
    return {};
}

Row predictLeaf(Context& context, const Row& args) {
    const auto rows = args[0];
    const auto poses = args[1];
    const auto output = args[2];
    const auto chain = context.get(rows, "chain");
    const auto states = context.get(rows, "states");
    const auto root = context.get(states, 1);
    const auto row = context.get(states, 2);
    const auto joint = context.get(row, "joint");
    const auto rootId = nodeField(context, root);
    const auto node = nodeField(context, row);
    const Pose base = readPose(context, poses, rootId);
    const Pose target = readPose(context, poses, node);
    const Vec offset = target.p - base.p;
    const double span = std::sqrt(offset.squared());
    const Vec animated = span < edgeEpsilon ? Vec{0, 0, 1} : offset * (1 / span);
    const Vec force = position(context, context.get(chain, "force"));
    const Vec current = position(context, row);
    const auto weights = motionWeights(context, joint, 1, 1, false);
    Vec point = velocity(context, row, current, target.p, force, weights);
    setPosition(context, row, current, 4);
    setPosition(context, row, target.p, 7);
    Vec goal = target.p;
    if (flag(context, chain, "bend")) {
        const Vec oldRoot = position(context, root);
        goal = oldRoot + base.p - oldRoot + animated * span;
    }
    setPosition(context, root, base.p);
    const Vec reference = direction(base.q.rotate(indexedVector(context, joint, 8)), animated);
    point = fitOrdinaryCone(context, joint, point + (goal - point) * weights.spring, base.p, reference, span);
    if (hasContacts(context, row)) {
        context.set(row, "len", span);
        point = projectStaticContacts(context, row, point, base.p, reference, 8);
    }
    setPosition(context, row, point);
    if (output.truth()) {
        const Quat turn = swing(animated, direction(point - base.p, animated));
        if (turn.w == 0 || span < edgeEpsilon)
            publishChainFallback(context, chain, states, poses, output);
        else {
            publishPose(context, output, rootId, base.p, turn, base.q);
            publishPose(context, output, node, point, turn, target.q);
        }
    }
    return {};
}

Row fitWorld(Context& context, const Row& args) {
    const auto rows = args[0];
    const auto input = args[1];
    const auto output = args[2];
    const bool project = args[3].truth();
    const auto chain = context.get(rows, "chain");
    const auto states = context.get(rows, "states");
    const auto rigid = context.get(rows, "rotation");
    const auto joints = context.get(chain, "j");
    const bool bent = flag(context, chain, "bend");
    const bool rootSwing = flag(context, chain, "root_swing");
    const bool publish = flag(context, rows, "publish");
    const bool emit = publish && rootSwing;
    const auto poses = flag(context, chain, "attach")
        ? attachedPoses(context, rows, input, output, nodeField(context, chain, "attach"), project) : input;
    const auto rootId = jointNode(context, context.get(joints, 1));
    Pose previous = readPose(context, poses, rootId);
    Vec rootPoint = previous.p;
    if (!rootSwing) {
        const auto base = context.get(output, rootId);
        if (base.truth() && indexFlag(context, base, 1)) rootPoint = position(context, base);
    }
    const auto root = context.get(states, 1);
    const Vec oldRoot = position(context, root);
    Vec parent = rootPoint;
    Vec previousParticle = oldRoot;
    setPosition(context, root, rootPoint);
    setPosition(context, root, rootPoint, 4);
    setPosition(context, root, previous.p, 7);
    setPosition(context, context.get(rows, 1), rootPoint);
    context.set(rows, "first", 2);
    Quat turn;
    setRotation(context, rigid, turn);
    const Vec force = project ? Vec{} : position(context, context.get(chain, "force"));
    const auto count = length(context, rows);
    int parentId = rootId;
    for (int n = 2; n <= count; ++n) {
        const auto edge = context.get(rows, n);
        const auto row = context.get(edge, "k");
        const auto joint = context.get(edge, "joint");
        const auto node = jointNode(context, joint);
        const Pose target = readPose(context, poses, node);
        const Vec offset = target.p - previous.p;
        const double span = std::sqrt(offset.squared());
        const Vec animated = direction(offset, {0, 0, 1});
        context.set(edge, "length", span);
        context.set(edge, "len", span);
        setVector(context, edge, animatedFields, animated);
        for (const auto* key : {"inputX", "dx", "count"})
            context.set(edge, key, {});
        Vec reference = bent && n > 2 ? turn.rotate(animated) : animated;
        const Vec current = position(context, row);
        Vec point = current;
        if (!project) {
            const auto weights = motionWeights(context, joint, 1, 1, false);
            point = velocity(context, row, current, target.p, force, weights);
            setPosition(context, row, current, 4);
            Vec goal = target.p;
            if (bent) {
                goal = previousParticle + rootPoint - oldRoot + reference * span;
                previousParticle = current;
            }
            point = point + (goal - point) * weights.spring;
        }
        setPosition(context, row, target.p, 7);
        if (indexFlag(context, joint, 8)) {
            const Vec authored = previous.q.rotate(indexedVector(context, joint, 8));
            setVector(context, edge, referenceFields, authored);
            reference = direction(turn.rotate(authored), animated);
        }
        const auto axis = context.get(edge, "axis");
        if (axis.truth()) {
            const Vec authored = previous.q.rotate(indexedVector(context, joint, 14));
            setVector(context, edge, axisFields, authored);
            const Vec normal = turn.rotate(authored);
            setPosition(context, axis, normal);
            const Vec candidate = direction(point - parent, reference);
            const Vec fitted = flag(context, axis, "hinge") ?
                fitHinge(setHinge(context, axis, normal, reference), candidate, numericIndex(context, joint, 12)) :
                orientedLimit(context, joint, reference, candidate, normal);
            point = parent + fitted * span;
        } else point = fitOrdinaryCone(context, joint, point, parent, reference, span);
        if (!flag(context, edge, "noContacts"))
            point = projectStaticContacts(context, edge, point, parent, reference, 8);
        setPosition(context, edge, point);
        setPosition(context, row, point);
        if (emit || (bent && n < count)) {
            const Quat swingTo = swing(animated, direction(point - parent, animated));
            if (bent) {
                turn = swingTo;
                setRotation(context, rigid, turn);
            }
            if (emit) {
                publishPose(context, output, parentId, previous.p + parent - previous.p, swingTo, previous.q);
                if (n == count) {
                    if (swingTo.w == 0 || span < edgeEpsilon)
                        publishChainFallback(context, chain, states, poses, output);
                    else publishPose(context, output, node, target.p + point - target.p, swingTo, target.q);
                }
            }
        }
        previous = target;
        parentId = node;
        parent = point;
    }
    if (publish && !emit) publishChainFallback(context, chain, states, poses, output);
    return {};
}

Row bindFitStrip(Context& context, const Row&) {
    return {context.function(fitStrip)};
}

Row bindWorldFitters(Context& context, const Row&) {
    return {context.function(predictLeaf), context.function(fitSwing), context.function(fitWorld)};
}

} // namespace

Vec fitOrientedPosition(Context& context, Value joint, Value axis, Vec point, Vec parent, Vec reference, double span) {
    const Vec candidate = direction(point - parent, reference);
    const Vec fitted = flag(context, axis, "hinge") ?
        fitHinge({vector(context, axis, {"x", "y", "z"}), vector(context, axis, {"a", "b", "c"}),
                  vector(context, axis, {"u", "v", "w"})}, candidate, numericIndex(context, joint, 12)) :
        orientedLimit(context, joint, reference, candidate, position(context, axis));
    return parent + fitted * span;
}

void installChainKernels(Context& context) {
    const auto kernels = context.table();
    using Kernel = Row (*)(Context&, const Row&);
    constexpr std::pair<const char*, Kernel> methods[] = {
        {"fitChain", fitChain}, {"fitContactCone", fitContactCone}, {"bindFitStrip", bindFitStrip},
        {"bindWorldFitters", bindWorldFitters}, {"integrateContact", integrateContact},
        {"integrateOrdinary", integrateOrdinary}, {"displaySaveMounts", displaySaveMounts},
        {"displayReframe", displayReframe}, {"displaySeed", displaySeed}
    };
    for (const auto& [name, method] : methods)
        context.set(kernels, name, context.function(method));
    context.setGlobal("IASPalChainKernels", kernels);
}

} // namespace ias::game::secondary
