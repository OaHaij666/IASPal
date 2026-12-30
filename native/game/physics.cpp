#include "physics.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace ias::game {
namespace {
using Json = nlohmann::json;
constexpr auto absent = std::numeric_limits<std::size_t>::max();

void require(bool ok, const char *message) {
    if (!ok)
        throw std::invalid_argument(message);
}
const Json &array(const Json &v) {
    require(v.is_array() && v.size() <= 65536, "invalid physics array");
    return v;
}

const Json &item(const Json &row, std::size_t i) {
    require(row.is_array(), "expected a physics array");
    return row.at(i);
}
bool truth(const Json &v) {
    return !v.is_null() && (!v.is_boolean() || v.get<bool>());
}
bool flag(const Json &row, std::size_t i) {
    return row.is_array() && row.size() > i && truth(row[i]);
}
bool flag(const Json &obj, const char *key) {
    const auto found = obj.find(key);
    return found != obj.end() && truth(*found);
}
bool populated(const Json &obj, const char *key) {
    const auto found = obj.find(key);
    return found != obj.end() && truth(*found) && !found->empty();
}
double number(const Json &v) {
    require(v.is_number(), "expected numeric physics value");
    const auto x = v.get<double>();
    require(std::isfinite(x), "non-finite physics value");
    return x;
}
double number(const Json &obj, const char *key, double fallback) {
    const auto found = obj.find(key);
    return found == obj.end() || found->is_null() ? fallback : number(*found);
}
Id index(const Json &v, std::size_t limit, Id min = 1) {
    const auto x = number(v);
    require(x >= min && x <= limit && x == std::floor(x), "physics index out of range");
    return static_cast<Id>(x);
}
Vec vec(const Json &row, std::size_t i = 0) {
    return {number(item(row, i)), number(item(row, i + 1)), number(item(row, i + 2))};
}
Quat quat(const Json &row) {
    return {number(item(row, 0)), number(item(row, 1)), number(item(row, 2)), number(item(row, 3))};
}
Quat normalized(Quat q) {
    const auto length = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    return length < 1.e-8 ? Quat{} : Quat{q.x / length, q.y / length, q.z / length, q.w / length};
}

Pose relative(const Pose &base, const Pose &p) {
    const auto inv = base.q.inverse();
    return {inv.rotate(p.p - base.p), inv * p.q};
}

Pose compose(const Pose &base, const Pose &p) {
    return {base.p + base.q.rotate(p.p), base.q * p.q};
}

bool finite(const Pose &p) {
    const auto &q = p.q;
    return std::isfinite(p.p.squared()) && std::isfinite(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
}

Rule parseRule(const Json &row, Id count, bool garment) {
    Rule r{};
    const auto &inputs = row.at("inputs");
    require(inputs.is_array() && (inputs.size() == 1 || inputs.size() == 2), "invalid driver inputs");
    for (const auto &in : inputs)
        r.inputs.push_back({index(item(in, 0), count), index(item(in, 1), count), quat(item(in, 2))});
    r.mode = flag(row, "mode") ? static_cast<int>(index(row.at("mode"), 3, 0)) : 0;
    r.influence = number(row, "influence", 1);
    const auto &axes = row.at("axes");
    require(axes.is_array() && axes.size() == 3, "invalid driver axes");
    for (std::size_t i = 0; i != 3; ++i) {
        auto &curve = r.curves[i];
        const auto &a = item(axes, i);
        curve.first = number(item(a, 0));
        curve.second = r.inputs.size() == 2 ? number(item(a, 1)) : 1;
        curve.axis = r.inputs.size() == 2 ? index(item(a, 2), 3) - 1 : 0;
        curve.kind = garment && flag(a, std::size_t{4}) ? index(item(a, 4), 4, 0) : 0;
        const auto &points = item(a, 3);
        require(points.is_array() && !points.empty() && points.size() <= 65536, "invalid curve points");
        for (const auto &point : points) {
            const auto angle = number(item(point, 0));
            require(curve.knots.empty() || angle > curve.knots.back().angle, "unsorted curve points");
            curve.knots.push_back({angle, vec(point, 1), {}});
        }
        if (curve.kind == 2 || curve.kind == 3) {
            const auto &tangents = item(a, 5);
            require(tangents.is_array() && tangents.size() == points.size(), "missing curve tangents");
            for (std::size_t n = 0; n != tangents.size(); ++n)
                curve.knots[n].tangent = vec(tangents[n]);
        }
    }
    return r;
}

Joint parseJoint(const Json &row, Id count, std::size_t columns) {
    Joint j{};
    const auto &owners = item(row, 0);
    require(owners.is_array() && owners.size() == 1, "invalid joint owner");
    j.node = index(owners[0], count);
    j.stiffness = number(item(row, 1));
    j.damping = number(item(row, 2));
    j.cosine = number(item(row, 3));
    j.sine = number(item(row, 4));
    j.radius = number(item(row, 5));
    if (flag(row, std::size_t{6})) {
        const auto &refs = item(row, 6);
        require(refs.is_array(), "invalid joint collider references");
        for (const auto &id : refs) {
            // The Lua reference skips missing optional collider references.
            const auto n = number(id);
            if (n > 0 && n <= columns && n == std::floor(n))
                j.contacts.push_back(static_cast<Id>(n) - 1);
        }
    }
    j.hasDirection = flag(row, std::size_t{7});
    if (j.hasDirection)
        j.direction = vec(row, 7);
    if (flag(row, std::size_t{10})) {
        const auto kind = item(row, 10).get<std::string>();
        require(kind == "HINGE" || kind == "ELLIPSE", "unsupported joint limit");
        j.limit = kind == "HINGE" ? Limit::Hinge : Limit::Ellipse;
        j.axis = vec(row, 13);
        j.angleX = number(item(row, 11));
        if (j.limit == Limit::Ellipse)
            j.angleY = number(item(row, 12));
    }
    return j;
}

// A rule-only V2 profile has no particle clock. Its observed pose still
// follows the garment dependency graph, including guided parents/drivers.
struct PoseDrivers {
    explicit PoseDrivers(std::size_t count) : byNode(count + 1), poses(count + 1), rows(count + 1) {}

    void bind(const Solver &solver) {
        for (const auto &b : solver.bones)
            byNode[b.id] = &b;
        std::vector<std::vector<const Bone *>> dependents(byNode.size());
        std::vector<unsigned char> pending(byNode.size());
        for (const auto &bone : solver.bones) {
            auto dependency = [&](Id id) {
                if (byNode[id]) {
                    dependents[id].push_back(&bone);
                    ++pending[bone.id];
                }
            };
            dependency(bone.parent);
            if (bone.rule) {
                for (const auto &driver : solver.rules[bone.rule - 1].inputs) {
                    dependency(driver.node);
                    dependency(driver.parent);
                }
            }
            if (!pending[bone.id])
                order.push_back(&bone);
        }
        for (std::size_t i = 0; i != order.size(); ++i) {
            for (const auto *consumer : dependents[order[i]->id]) {
                if (--pending[consumer->id] == 0)
                    order.push_back(consumer);
            }
        }
        require(order.size() == solver.bones.size(), "cyclic garment driver");
    }

    void apply(Solver &solver) {
        for (auto id : solver.read)
            poses[id] = solver.output[id] = solver.input[id];
        for (const auto *bone : order) {
            const auto &b = *bone;
            auto &row = rows[b.id];
            row = b.passive ? relative(solver.input[b.parent], solver.input[b.id]) : b.rest;
            if (b.rule)
                row.q = row.q * solver.rules[b.rule - 1].evaluate(poses);
            poses[b.id] = compose(poses[b.parent], row);
        }
        for (const auto &b : solver.bones) {
            auto row = rows[b.id];
            // In the Lua host passive rows receive the live local
            // rotation on writeback even when observed by another rule.
            row.q = b.passive ? relative(solver.input[b.parent], solver.input[b.id]).q : normalized(row.q);
            solver.output[b.id] = compose(solver.output[b.parent], row);
        }
    }

    std::vector<const Bone *> byNode, order;
    Poses poses, rows;
};

void validateGarment(const Json &def, const Json &parents, const Solver &s, Id count) {
    const auto &schedule = def.at("poseChainOrder");
    require(schedule.is_array() && schedule.size() == s.chains.size(), "invalid garment chain schedule");
    for (std::size_t i = 0; i != schedule.size(); ++i)
        require(index(schedule[i], schedule.size()) == i + 1, "garment requires a coupled chain schedule");
    require(parents.is_array() && parents.size() == count, "missing garment parent hierarchy");

    std::vector<unsigned char> locals(count + 1), physics(count + 1), solved(count + 1), targets(count + 1);
    for (const auto &b : s.bones) {
        locals[b.id] = true;
        require(index(parents[b.id - 1], count, 0) == b.parent, "mismatched garment parent hierarchy");
    }
    for (const auto &ch : s.chains) {
        physics[ch.attach] = ch.attach != 0;
        for (std::size_t i = 0; i != ch.joints.size(); ++i) {
            const auto &joint = ch.joints[i];
            physics[joint.node] = true;
            if (i || ch.swing)
                solved[joint.node] = true;
            for (const auto c : joint.contacts)
                physics[s.cols[c].first] = physics[s.cols[c].second] = true;
        }
    }
    const auto &definitions = def.at("rules");
    for (std::size_t i = 0; i != s.rules.size(); ++i) {
        const auto &r = definitions[i];
        require(!flag(r, "physical") || s.chains.empty(), "physical feedback garment driver");
        auto id = index(r.at("target"), count);
        auto b = std::find_if(s.bones.begin(), s.bones.end(), [id](const Bone &bone) { return bone.id == id; });
        require(b != s.bones.end() && b->rule == i + 1 && (s.chains.empty() || !b->passive) && !targets[id],
                "garment requires a guided target");
        targets[id] = true;
    }
    if (s.chains.empty())
        return;
    auto clear = [&](Id node, const std::vector<unsigned char> &restricted, bool checkTargets) {
        for (Id traversed = 0; node != 0 && traversed < count; ++traversed) {
            if (restricted[node] || (checkTargets && targets[node]))
                return false;
            node = index(parents[node - 1], count, 0);
        }
        return node == 0;
    };
    for (std::size_t i = 0; i != s.rules.size(); ++i) {
        const auto &rule = s.rules[i];
        for (const auto &driver : rule.inputs)
            require(!locals[driver.node] && !locals[driver.parent] &&
                        clear(driver.node, solved, true) && clear(driver.parent, solved, true),
                    "garment driver reads a guided or simulated bone");
    }
    for (const auto &b : s.bones)
        require(!b.rule || (targets[b.id] && clear(b.id, solved, false)), "garment target depends on physics");
    for (Id id = 1; id <= count; ++id)
        if (physics[id])
            require(clear(id, targets, false), "physics reads a guided garment bone");
}

std::unique_ptr<Solver> parseProfile(const Json &def, const Json &parents, Id count) {
    require(!populated(def, "links"), "linked strip physics requires the coupled solver");
    require(!populated(def, "dynamic"), "dynamic collider physics requires the coupled solver");
    require(!flag(def, "contactSolver"), "continuous contact physics requires the swept solver");
    auto s = std::make_unique<Solver>(count);
    s->fixed = number(def, "fixed_dt", 1.0 / 60);
    require(s->fixed >= 1.0 / 240 - 1.e-9 && s->fixed <= 1.0 / 15 + 1.e-8, "invalid fixed step");
    const bool garment = flag(def, "poseVersion");
    if (garment)
        require(index(def.at("poseVersion"), 2, 2) == 2, "unsupported garment version");
    for (const auto &id : array(def.at("sources")))
        s->sources.push_back(index(id, count));
    require(s->sources.size() <= count, "invalid source count");
    for (const auto &row : array(def.at("rules")))
        s->rules.push_back(parseRule(row, count, garment));
    for (const auto &row : array(def.at("localBones"))) {
        auto &b = s->bones.emplace_back();
        b.id = index(item(row, 0), count);
        b.parent = index(item(row, 1), count);
        b.rest = {vec(item(row, 2)), quat(item(row, 3))};
        b.rule = flag(row, std::size_t{4}) ? index(item(row, 4), s->rules.size()) : 0;
        b.passive = flag(row, std::size_t{6});
    }
    require(!s->bones.empty() && s->bones.size() <= count, "invalid animated bone count");
    for (const auto &row : array(def.at("cols"))) {
        auto &c = s->cols.emplace_back();
        c.first = index(item(row, 0), count);
        c.second = index(item(row, 1), count);
        c.a = vec(row, 2);
        c.b = vec(row, 5);
        c.radius = number(item(row, 8));
        c.type = static_cast<int>(index(item(row, 9), 2, 0));
        c.inside = flag(row, std::size_t{10});
        require(c.type != 2 || c.b.squared() >= 1.e-14, "zero plane normal");
    }
    for (const auto &row : array(def.at("chains"))) {
        require(number(row, "segment_count", 0) == 0, "swept segment requires the swept solver");
        auto &ch = s->chains.emplace_back();
        ch.swing = flag(row, "root_swing");
        ch.bend = flag(row, "bend");
        ch.attach = flag(row, "attach") ? index(row.at("attach"), count) : 0;
        ch.force = vec(row.at("force"));
        const auto &joints = row.at("j");
        require(joints.is_array() && joints.size() >= 2 && joints.size() <= count, "invalid chain length");
        for (const auto &joint : joints)
            ch.joints.push_back(parseJoint(joint, count, s->cols.size()));
    }
    require(!s->chains.empty() || !s->rules.empty(), "empty physics profile");
    if (garment)
        validateGarment(def, parents, *s, count);
    s->prepare();
    return s;
}
} // namespace

struct PhysicsState::Profile {
    Json definition;
    std::string variant;
    std::unique_ptr<Solver> solver;
    std::unique_ptr<PoseDrivers> poseDrivers;
    std::vector<std::size_t> ids;
    bool restart = true;
};

PhysicsState::PhysicsState() = default;
PhysicsState::~PhysicsState() = default;

void PhysicsState::configure(const Json &definitions, const std::unordered_set<std::string> &activeVariants,
                             std::size_t boneCount) {
    require(definitions.is_array() && boneCount <= 65536, "invalid physics profiles or skeleton size");
    std::vector<std::unique_ptr<Profile>> next;
    std::vector<PhysicsIssue> issues;
    for (const auto &definition : definitions) {
        std::string variant;
        try {
            variant = definition.value("fid", std::string{});
            if (!variant.empty() && !activeVariants.count(variant))
                continue;
            auto existing = std::find_if(profiles_.begin(), profiles_.end(), [&](const auto &previous) {
                return previous && previous->definition == definition && frame_.poses.size() == boneCount;
            });
            if (existing != profiles_.end()) {
                next.push_back(std::move(*existing));
                continue;
            }
            const auto &def = definition.at("definition");
            const auto count = index(def.at("count"), 65536);
            auto profile = std::make_unique<Profile>();
            profile->ids.resize(count + 1, absent);
            for (const auto &pair : array(definition.at("ids"))) {
                const auto local = index(item(pair, 0), count);
                require(profile->ids[local] == absent, "duplicate physics node mapping");
                profile->ids[local] = index(item(pair, 1), boneCount) - 1;
            }
            const auto parents = definition.find("parents");
            static const Json noParents;
            profile->solver = parseProfile(def, parents != definition.end() ? *parents : noParents, count);
            if (profile->solver->chains.empty() && flag(def, "poseVersion")) {
                profile->poseDrivers = std::make_unique<PoseDrivers>(count);
                profile->poseDrivers->bind(*profile->solver);
            }
            for (auto id : profile->solver->read)
                require(profile->ids[id] != absent, "missing physics source mapping");
            for (const auto &b : profile->solver->bones)
                require(profile->ids[b.id] != absent, "missing physics output mapping");
            profile->variant = variant;
            profile->definition = definition;
            next.push_back(std::move(profile));
        } catch (const std::exception &e) {
            issues.push_back({variant, e.what()});
        }
    }
    std::stable_sort(next.begin(), next.end(), [](const auto &a, const auto &b) {
        return a->variant < b->variant;
    });
    profiles_ = std::move(next);
    issues_ = std::move(issues);
    sampleIndices_.clear();
    for (const auto &p : profiles_) {
        for (auto id : p->solver->read)
            sampleIndices_.push_back(p->ids[id]);
        for (const auto &bone : p->solver->bones)
            sampleIndices_.push_back(p->ids[bone.id]);
    }
    std::sort(sampleIndices_.begin(), sampleIndices_.end());
    sampleIndices_.erase(std::unique(sampleIndices_.begin(), sampleIndices_.end()), sampleIndices_.end());
    samples_.resize(boneCount);
    frame_.poses.resize(boneCount);
    frame_.written.resize(boneCount);
}

void PhysicsState::reset() {
    hasOrigin_ = false;
    for (auto &p : profiles_)
        p->restart = true;
}

const PhysicsFrame &PhysicsState::step(const Poses &animated, const Pose &componentWorld, std::size_t centerIndex,
                                       double skinScale, double inertia, double dt, bool enabled) {
    std::fill(frame_.written.begin(), frame_.written.end(), 0);
    frame_.ticks = frame_.resets = 0;
    if (!enabled || profiles_.empty()) {
        reset();
        return frame_;
    }
    require(animated.size() == frame_.poses.size() && centerIndex < animated.size(), "invalid physics pose size");
    require(std::isfinite(dt) && dt >= 0 && std::isfinite(skinScale) && skinScale > 0 &&
                std::isfinite(inertia) && finite(componentWorld) && finite(animated[centerIndex]),
            "invalid physics frame");
    const auto origin = componentWorld.p;
    const auto basis = componentWorld.q;
    const auto inverse = basis.inverse();
    const auto anchor = origin + basis.rotate(animated[centerIndex].p);
    const auto factor = 100 * skinScale;
    const bool restart = !hasOrigin_ || (origin - origin_).squared() > 90000 || scale_ != skinScale;
    follow_ = restart ? Vec{} : follow_ + (anchor - anchor_) * (1 - std::clamp(inertia, 0.0, 1.0));
    origin_ = origin;
    anchor_ = anchor;
    scale_ = skinScale;
    hasOrigin_ = true;
    const auto offset = origin - follow_;
    for (auto id : sampleIndices_) {
        const auto &anim = animated[id];
        require(finite(anim), "non-finite animated physics input");
        const auto point = offset + basis.rotate(anim.p);
        const auto turn = basis * anim.q;
        samples_[id] = {{-point.x / factor, point.y / factor, point.z / factor},
                        {turn.x, -turn.y, -turn.z, turn.w}};
    }
    for (auto &profile : profiles_) {
        auto &solver = *profile->solver;
        for (auto id : solver.read)
            solver.input[id] = samples_[profile->ids[id]];
        Result result{};
        if (profile->poseDrivers)
            profile->poseDrivers->apply(solver);
        else
            result = solver.step(dt, restart || profile->restart);
        profile->restart = false;
        frame_.ticks += result.ticks;
        frame_.resets += result.reset;
        for (const auto &b : solver.bones) {
            const auto global = profile->ids[b.id];
            const auto &o = solver.output[b.id];
            const auto d = o.p - samples_[global].p;
            const auto point = Vec{-d.x, d.y, d.z} * factor;
            const auto rot = inverse * Quat{o.q.x, -o.q.y, -o.q.z, o.q.w};
            if (!finite({point, rot}) || point.squared() >= 62500 || std::abs(rot.w) > 1.001) {
                reset();
                throw std::runtime_error("Physics output diverged for variant " + profile->variant +
                                         " at node " + std::to_string(b.id));
            }
            frame_.poses[global] = {animated[global].p + inverse.rotate(point), rot};
            frame_.written[global] = true;
        }
    }
    return frame_;
}

} // namespace ias::game
