// IAS 2.2.1 point-chain solver. Preserve the order of operations in
// the IAS 2.2.1 reference implementation, particularly when translating large world origins.
#include "solver.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace ias {
using std::abs;
using std::clamp;
using std::sqrt;
constexpr double pi = 3.14159265358979323846;
constexpr Vec up{0, 0, 1};
static Vec direction(Vec v, Vec fallback) {
    const auto d = v.squared();
    return d < 1.e-14 ? fallback : v * (1 / sqrt(d));
}
static Vec unit(Vec v, Vec fallback) {
    const auto d = sqrt(v.squared());
    return d > 1.e-7 ? v * (1 / d) : fallback;
}
static Vec plane(Vec v, Vec n) { return v - n * v.dot(n); }
static Vec orthogonal(Vec v) { return unit(v.cross(abs(v.x) < .8 ? Vec{1, 0, 0} : Vec{0, 1, 0}), up); }
Vec Quat::rotate(Vec v) const {
    const Vec t = Vec{x, y, z}.cross(v) * 2;
    return {v.x + w * t.x + y * t.z - z * t.y, v.y + w * t.y + z * t.x - x * t.z,
            v.z + w * t.z + x * t.y - y * t.x};
}
Quat Quat::operator*(Quat b) const {
    return {w * b.x + x * b.w + y * b.z - z * b.y, w * b.y - x * b.z + y * b.w + z * b.x,
            w * b.z + x * b.y - y * b.x + z * b.w, w * b.w - x * b.x - y * b.y - z * b.z};
}
static Quat normalized(Quat q) {
    const auto d = sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    if (d < 1.e-8)
        return {};
    return {q.x / d, q.y / d, q.z / d, q.w / d};
}
static Quat swing(Vec a, Vec b) {
    const double w = 1 + a.x * b.x + a.y * b.y + a.z * b.z;
    if (w < 1.e-7) {
        auto v = direction(abs(a.x) < .8 ? Vec{0, a.z, -a.y} : Vec{-a.z, 0, a.x}, up);
        return {v.x, v.y, v.z, 0};
    }
    auto v = a.cross(b);
    const double k = 1 / sqrt(v.squared() + w * w);
    return {v.x * k, v.y * k, v.z * k, w * k};
}
static Pose compose(const Pose &base, const Pose &p) {
    auto [x, y, z, w] = base.q;
    const auto t = Vec{x, y, z}.cross(p.p) * 2;
    Vec v = base.p + p.p;
    return {{v.x + w * t.x + y * t.z - z * t.y, v.y + w * t.y + z * t.x - x * t.z,
             v.z + w * t.z + x * t.y - y * t.x},
            base.q * p.q};
}
static Pose relative(const Pose &base, const Pose &p) {
    auto inv = base.q.inverse();
    return {inv.rotate(p.p - base.p), inv * p.q};
}
static Pose blend(const Pose &a, const Pose &b, double t) {
    auto [x, y, z, w] = a.q;
    auto [i, j, k, s] = b.q;
    if (x * i + y * j + z * k + w * s < 0) {
        i = -i;
        j = -j;
        k = -k;
        s = -s;
    }
    x += t * (i - x);
    y += t * (j - y);
    z += t * (k - z);
    w += t * (s - w);
    auto inv = 1 / sqrt(x * x + y * y + z * z + w * w);
    return {a.p + (b.p - a.p) * t, {x * inv, y * inv, z * inv, w * inv}};
}
static Pose moved(const Pose &p, const Pose &src, const Pose &dst, const Quat &delta) {
    return {dst.p + delta.rotate(p.p - src.p), delta * p.q};
}
Pose Anchor::frame(const Poses &sample, const Poses &results) const {
    if (!attach)
        return sample[root];
    return moved(sample[root], sample[attach], results[attach],
                 results[attach].q * sample[attach].q.inverse());
}
void Collider::sample(const Poses &pose) {
    start = pose[first].q.rotate(a) + pose[first].p;
    axis = pose[second].q.rotate(b) + pose[second].p - start;
    auto d = axis.squared();
    reciprocal = type == 1 && d > 1.e-12 ? 1 / d : 0;
    if (type == 2)
        axis = direction(pose[first].q.rotate(b), up);
}
Vec Collider::project(Vec point, double width, Vec fallback) const {
    Vec delta = point - start;
    if (type == 2) {
        double push = width + radius - delta.dot(axis);
        return push > 0 ? point + axis * push : point;
    }
    delta = delta - axis * clamp(delta.dot(axis) * reciprocal, 0., 1.);
    double r = inside ? std::max(0., radius - width) : width + radius;
    if (inside ? delta.squared() > r * r : delta.squared() < r * r)
        return point - delta + direction(delta, fallback) * r;
    return point;
}
Vec Joint::constrain(Vec v, Vec parent, Vec desired, double length, Vec normal) const {
    Vec candidate = ias::direction(v - parent, desired);
    double dot = clamp(desired.dot(candidate), -1., 1.);
    if (limit == Limit::Cone) {
        if (dot < cosine) {
            auto tangent = ias::direction(candidate - desired * dot, {});
            candidate = tangent == Vec{} ? desired : desired * cosine + tangent * sine;
        }
    } else {
        normal = unit(normal, {1, 0, 0});
        if (limit == Limit::Hinge) {
            desired = unit(plane(desired, normal), orthogonal(normal));
            candidate = unit(plane(candidate, normal), desired);
            auto t = clamp(std::atan2(normal.dot(desired.cross(candidate)), desired.dot(candidate)), -angleX,
                           angleX);
            candidate = desired * std::cos(t) + normal.cross(desired) * std::sin(t);
        } else {
            auto tx = unit(plane(normal, desired), orthogonal(desired));
            auto radial = unit(plane(candidate, desired), tx);
            auto x = radial.dot(tx), y = radial.dot(desired.cross(tx));
            double denominator = 0;
            if (abs(x) > 1.e-6) {
                if (angleX <= 1.e-6)
                    return parent + desired * length;
                denominator += (x / angleX) * (x / angleX);
            }
            if (abs(y) > 1.e-6) {
                if (angleY <= 1.e-6)
                    return parent + desired * length;
                denominator += (y / angleY) * (y / angleY);
            }
            double angle = denominator > 0 ? std::min(pi, 1 / sqrt(denominator)) : pi;
            if (std::acos(dot) > angle)
                candidate = desired * std::cos(angle) + radial * std::sin(angle);
        }
    }
    return parent + candidate * length;
}

Solver::Solver(Id n)
    : input(n + 1), output(n + 1), pose(n + 1), previous(n + 1), substep(n + 1), local(n + 1), branch(n + 1),
      solved(n + 1), current(n + 1), prior(n + 1), shown(n + 1), resolved(n + 1), driven(n + 1), ready(n + 1),
      inherited(n + 1) {}

void Solver::prepare() {
    // Keep ids stable across wardrobe changes, not pointers to Lua input rows.
    std::vector<bool> needs(input.size()), known(input.size());
    for (auto id : sources)
        known[id] = needs[id] = true;
    for (auto &rule : rules)
        for (auto &driver : rule.inputs)
            needs[driver.node] = needs[driver.parent] = true;
    for (auto &b : bones) {
        if (!known[b.parent] || known[b.id])
            throw std::invalid_argument("invalid bone order");
        known[b.id] = true;
        if (b.passive)
            needs[b.id] = needs[b.parent] = true;
    }
    for (Id i = 1; i < input.size(); ++i) {
        if (known[i])
            active.push_back(i);
        if (needs[i])
            read.push_back(i);
    }
    std::vector<Id> roots(input.size());
    for (auto &c : cols)
        if (!known[c.first] || !known[c.second])
            throw std::invalid_argument("unknown collider bone");
    for (auto &ch : chains) {
        if (ch.attach && !driven[ch.attach])
            throw std::invalid_argument("missing chain parent");
        auto root = ch.joints.front().node;
        auto index = ch.attach ? 0 : roots[root];
        if (!index) {
            anchors.push_back({root, ch.attach, {}});
            index = static_cast<Id>(anchors.size());
            if (!ch.attach)
                roots[root] = index;
        }
        if (!known[root])
            throw std::invalid_argument("unknown root");
        for (size_t n = ch.swing ? 0 : 1; n < ch.joints.size(); ++n) {
            Id id = ch.joints[n].node;
            if (!known[id])
                throw std::invalid_argument("unknown joint");
            anchors[index - 1].nodes.push_back(id);
            driven[id] = true;
        }
    }
}
void Solver::sample() {
    for (auto id : sources)
        pose[id] = input[id];
    for (auto &b : bones) {
        auto &p = local[b.id];
        p = b.passive ? relative(input[b.parent], input[b.id]) : b.rest;
        if (b.rule)
            p.q = p.q * rules[b.rule - 1].evaluate(input);
        pose[b.id] = compose(pose[b.parent], p);
    }
}

void Solver::integrate(Chain &ch, const Poses &sample, bool reset) {
    auto &joints = ch.joints;
    if (ch.attach) {
        const auto &src = sample[ch.attach], &dst = solved[ch.attach];
        auto delta = dst.q * src.q.inverse();
        for (auto &j : joints)
            branch[j.node] = moved(sample[j.node], src, dst, delta);
    }
    const auto &target = ch.attach ? branch : sample;
    Quat basis;
    for (auto &j : joints)
        j.last = j.position;
    const auto &root = joints.front();
    for (size_t n = 0; n < joints.size(); ++n) {
        auto &j = joints[n];
        Vec p = target[j.node].p;
        if (n == 0 || reset) {
            j.position = j.previous = (!reset && !ch.swing && ready[j.node]) ? solved[j.node].p : p;
        } else {
            const auto &prev = joints[n - 1];
            const auto &mount = target[prev.node];
            Vec diff = p - mount.p;
            double length = sqrt(diff.squared());
            Vec original = direction(diff, up), desired = basis.rotate(original);
            Vec candidate = j.position + (j.position - j.previous) * (1 - j.damping) +
                            (p - j.rest) * j.damping + ch.force;
            Vec goal = ch.bend ? prev.last + root.position - root.last + desired * length : p;
            candidate = candidate + (goal - candidate) * j.stiffness;
            if (j.hasDirection)
                desired = direction(basis.rotate(mount.q.rotate(j.direction)), original);
            Vec axis;
            if (j.limit != Limit::Cone)
                axis = basis.rotate(mount.q.rotate(j.axis));
            candidate = j.constrain(candidate, prev.position, desired, length, axis);
            if (!j.contacts.empty()) {
                for (int i = 0; i < 8; ++i) {
                    Vec point = candidate;
                    for (auto id : j.contacts)
                        point = cols[id].project(point, j.radius, desired);
                    auto d = point - candidate;
                    if (abs(d.x) + abs(d.y) + abs(d.z) < 1.e-6)
                        break;
                    point = j.constrain(point, prev.position, desired, length, axis);
                    if (point == candidate)
                        break;
                    candidate = point;
                }
            }
            j.previous = j.position;
            j.position = candidate;
            if (ch.bend && n + 1 < joints.size())
                basis = swing(original, direction(candidate - prev.position, original));
        }
        j.rest = p;
    }
    // Publish after solving the entire chain. Attachments can then sample
    // their parent's solved orientation within this very same fixed tick.
    for (size_t i = ch.swing ? 0 : 1; i < joints.size(); ++i) {
        const auto &j = joints[i];
        const auto &src = target[j.node];
        Quat turn;
        if (i + 1 < joints.size() || ch.swing) {
            const auto &other = joints[i + 1 < joints.size() ? i + 1 : i - 1];
            Vec a = direction(target[other.node].p - src.p, up);
            turn = swing(a, direction(other.position - j.position, a));
        }
        solved[j.node] = {src.p + j.position - src.p, turn * src.q};
        ready[j.node] = true;
    }
}
void Solver::tick(const Poses &sample, bool reset) {
    for (auto &c : cols)
        c.sample(sample);
    for (auto &ch : chains)
        integrate(ch, sample, reset);
    prior.swap(current);
    hasPrior = !reset;
    for (const auto &a : anchors) {
        auto frame = a.frame(sample, solved);
        for (auto id : a.nodes)
            current[id] = relative(frame, solved[id]);
    }
}
void Solver::display() {
    const double phase = remainder / fixed;
    for (const auto &a : anchors) {
        auto frame = a.frame(pose, shown);
        for (auto id : a.nodes) {
            auto p = hasPrior ? blend(prior[id], current[id], phase) : current[id];
            shown[id] = compose(frame, p);
        }
    }
    // Reconstruct the local writes first, as the game does. An unsimulated
    // helper between driven joints inherits the current animated local pose.
    for (auto &b : bones) {
        auto i = b.id, parent = b.parent;
        auto value = local[i];
        if (!b.passive && driven[i]) {
            value = relative(inherited[parent] ? resolved[parent] : pose[parent], shown[i]);
            resolved[i] = shown[i];
            inherited[i] = true;
        } else {
            inherited[i] = inherited[parent];
            if (inherited[i])
                resolved[i] = compose(resolved[parent], value);
            if (b.passive)
                value = relative(input[parent], input[i]);
        }
        if (!b.passive)
            value.q = normalized(value.q);
        output[i] = compose(output[parent], value);
    }
}

Result Solver::step(double dt, bool restart) {
    sample();
    for (auto id : sources)
        output[id] = input[id];
    if (chains.empty()) {
        display();
        return {0, false};
    }
    bool reset = restart || !initialized || dt > fixed * 8 + 1.e-7;
    if (!reset)
        for (const auto &a : anchors) {
            if ((previous[a.root].p - pose[a.root].p).squared() > 9) {
                reset = true;
                break;
            }
        }
    int steps = 1;
    if (reset) {
        remainder = 0;
        tick(pose, true);
    } else {
        const auto carry = remainder;
        steps = static_cast<int>(std::floor((carry + dt) / fixed + 1.e-7));
        remainder = std::max(0., carry + dt - steps * fixed);
        for (int j = 1; j <= steps; ++j) {
            double fraction = dt > 0 ? std::min(1., (fixed * j - carry) / dt) : 1.;
            if (fraction == 1)
                tick(pose, false);
            else {
                for (auto i : active)
                    substep[i] = blend(previous[i], pose[i], fraction);
                tick(substep, false);
            }
        }
    }
    display();
    previous.swap(pose);
    initialized = true;
    return {steps, reset};
}
} // namespace ias
