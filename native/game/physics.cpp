#include "physics.hpp"
#include "point_definition.hpp"
#include "generated/secondary_solver.hpp"
#include "secondary_builtins.hpp"
#include "secondary_chain.hpp"
#include "secondary_constraints.hpp"
#include "secondary_contact.hpp"
#include "secondary_direct.hpp"
#include "secondary_extra.hpp"
#include "secondary_frame.hpp"
#include "secondary_local_strip.hpp"
#include "secondary_ordinary_host.hpp"
#include "secondary_pose.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <limits>
#include <map>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string_view>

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
bool flag(const Json &obj, const char *key) {
    const auto found = obj.find(key);
    return found != obj.end() && !found->is_null() && (!found->is_boolean() || found->get<bool>());
}
Id index(const Json &v, std::size_t limit, Id min = 1) {
    require(v.is_number(), "expected numeric physics index");
    const auto x = v.get<double>();
    require(x >= min && x <= limit && x == std::floor(x), "physics index out of range");
    return static_cast<Id>(x);
}

bool finite(const Pose &p) {
    const auto &q = p.q;
    return std::isfinite(p.p.squared()) && std::isfinite(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
}

Quat normalized(Quat q) {
    const auto n = std::sqrt(q.x*q.x + q.y*q.y + q.z*q.z + q.w*q.w);
    return n < 1.e-8 ? Quat{} : Quat{q.x/n, q.y/n, q.z/n, q.w/n};
}

// Scale the shortest rotation from the animated pose to the solved pose.
Quat scaleRotation(Quat animated, Quat solved, double amplitude) {
    const auto delta = solved * animated.inverse();
    const Vec axis{delta.x, delta.y, delta.z};
    const double length = std::sqrt(axis.squared());
    if (length < 1.e-12)
        return animated;
    const double halfAngle = std::atan2(length, std::abs(delta.w)) * amplitude;
    const double scale = (delta.w < 0 ? -1 : 1) * std::sin(halfAngle) / length;
    return normalized(Quat{axis.x * scale, axis.y * scale, axis.z * scale, std::cos(halfAngle)} * animated);
}

using secondary::Context;
using secondary::Row;
using secondary::Value;

Value readDescriptor(Context &context, const Json &value, unsigned depth = 0) {
    require(depth < 48, "physics descriptor nesting too deep");
    if (value.is_array()) {
        Row items;
        for (const auto &child : array(value))
            items.append(readDescriptor(context, child, depth + 1));
        return context.table(items);
    }
    if (value.is_object()) {
        const auto result = context.table();
        for (const auto &[key, child] : value.items())
            context.set(result, context.text(key), readDescriptor(context, child, depth + 1));
        return result;
    }
    if (value.is_boolean())
        return value.get<bool>();
    if (value.is_number())
        return value.get<double>();
    if (value.is_string())
        return context.text(value.get_ref<const std::string &>());
    return {};
}

void storePose(Context &context, Value row, const Pose &pose) {
    context.writeNumericPrefix(row, std::array{pose.p.x, pose.p.y, pose.p.z,
                                               pose.q.x, pose.q.y, pose.q.z, pose.q.w});
}

Vec readPosition(Context &context, Value row) {
    if (const auto *v = context.inlinePrefix(row, 3))
        return {v[0].number(), v[1].number(), v[2].number()};
    return {context.get(row, 1).number(), context.get(row, 2).number(), context.get(row, 3).number()};
}

Quat readRotation(Context &context, Value row) {
    if (const auto *v = context.inlinePrefix(row, 4))
        return {v[0].number(), v[1].number(), v[2].number(), v[3].number()};
    return {context.get(row, 1).number(), context.get(row, 2).number(),
            context.get(row, 3).number(), context.get(row, 4).number()};
}

Pose compose(const Pose &parent, const Pose &local) {
    const auto [i, j, k, w] = parent.q;
    const auto [x, y, z] = local.p;
    const auto [a, b, c] = Vec{i, j, k}.cross(local.p) * 2;
    return {{parent.p.x + x + w * a + j * c - k * b,
             parent.p.y + y + w * b + k * a - i * c,
             parent.p.z + z + w * c + i * b - j * a},
            parent.q * local.q};
}

} // namespace

struct PhysicsState::SecondaryMotion {
    Context context;
    Value solver;
    std::map<std::string, unsigned> sharedKeys;
    std::vector<Value> roots;
    unsigned linked = 0;

    SecondaryMotion() {
        secondary::installBuiltins(context);
        secondary::installChainKernels(context);
        secondary::installConstraintKernels(context);
        secondary::installContactKernels(context);
        secondary::installDirectHosts(context);
        secondary::installFrameKernels(context);
        secondary::installGarmentKernels(context);
        secondary::installTailKernels(context);
        secondary::installComponentKernels(context);
        secondary::installLocalStrip(context);
        secondary::installOrdinaryHost(context);
        secondary::installPoseKernels(context);
        solver = secondary::loadSolver(context);
    }

    Value scope() {
        const bool paired = std::any_of(sharedKeys.begin(), sharedKeys.end(),
                                        [](const auto &key) { return key.second > 1; });
        if (linked < 2 && !paired)
            return {};
        const auto result = context.table();
        for (const auto &[key, count] : sharedKeys)
            context.set(result, context.text(key), count > 1);
        context.set(result, "paired", paired);
        context.set(result, "components", linked > 1);
        return result;
    }
};

struct PhysicsState::Profile {
    struct BoneWrite {
        Id node, parent;
        bool parentWritten;
    };

    Json definition;
    std::string variant;
    std::unique_ptr<Solver> points;
    Value state, root, stepRoot, leaves, positions, rotations;
    std::vector<Value> inputRows;
    std::vector<BoneWrite> bones;
    std::vector<std::string> shareKeys;
    std::vector<std::size_t> ids;
    std::vector<Id> reads, writes;
    Poses output;
    bool linked = false, shareable = false, restart = true, previous = false;

    void bind(SecondaryMotion &motion, const Json &def, const Json &parents,
              const std::vector<std::string> &boneNames) {
        auto &context = motion.context;
        const auto descriptor = readDescriptor(context, def);
        const auto input = context.table();
        const auto names = context.table();
        inputRows.resize(ids.size());
        for (auto id : reads) {
            inputRows[id] = context.table({0, 0, 0, 0, 0, 0, 1});
            context.set(input, id, inputRows[id]);
            if (!boneNames.empty())
                context.set(names, context.text(boneNames[ids[id]]), id);
        }

        const auto bindProfile = context.get(motion.solver, "bindProfile");
        const auto &name = variant.empty() ? std::string("avatar") : variant;
        state = context.invoke(bindProfile, {descriptor, input, names, context.text(name),
                                              readDescriptor(context, parents),
                                              readDescriptor(context, def.value("resourceVersion", Json()))})[0];
        require(state.isTable(), "invalid IAS physics state");
        root = context.get(state, "root");
        stepRoot = context.get(root, "step");
        leaves = context.get(state, "leaves");
        const auto unit = context.get(state, "u");
        positions = context.get(unit, "positions");
        rotations = context.get(unit, "rotations");
        linked = context.get(descriptor, "links").truth();
        shareable = context.get(descriptor, "shareable").truth();
        const auto tails = context.get(descriptor, "tailRecovery");
        if (!linked && !shareable && !context.get(descriptor, "dynamic").truth() &&
            !context.get(descriptor, "contactSolver").truth() && (!tails.isTable() || !context.length(tails)) &&
            !context.get(root, "garment").truth() && !context.get(root, "views").truth()) {
            try {
                points = bindPointDefinition(def, parents);
            } catch (const std::invalid_argument &) {
                // The independent solver accepts a narrower descriptor subset.
            } catch (const Json::exception &) {
                // The full native solver already validated the descriptor.
            }
        }

        if (!linked && shareable) {
            const auto chains = context.get(descriptor, "chains");
            for (std::size_t i = 1; i <= context.length(chains); ++i) {
                const auto key = context.get(context.get(chains, i), "shareKey");
                if (key.isString())
                    shareKeys.emplace_back(key.string());
            }
        }
        std::vector<bool> seen(ids.size());
        for (const auto &row : def.at("localBones")) {
            const auto id = index(row[0], ids.size() - 1);
            const auto parent = index(row[1], ids.size() - 1);
            bones.push_back({id, parent, seen[parent]});
            seen[id] = true;
        }
    }

    Result step(SecondaryMotion &motion, const Poses &samples, double dt, bool reset, Value scope) {
        if (points) {
            for (auto id : points->read)
                points->input[id] = samples[ids[id]];
            try {
                const auto result = points->step(dt, reset || restart);
                if (std::all_of(writes.begin(), writes.end(), [&](Id id) { return finite(points->output[id]); }))
                    return result;
            } catch (const std::exception &) {
                // Retry this profile in the full native solver.
            }
            points.reset();
            restart = true;
        }

        auto &context = motion.context;
        for (auto id : reads)
            storePose(context, inputRows[id], samples[ids[id]]);
        const auto leafCount = context.length(leaves);
        for (std::size_t i = 1; i <= leafCount; ++i) {
            const auto leaf = context.get(leaves, i);
            if (reset || restart || !previous)
                context.set(leaf, "previous", {});
            context.set(leaf, "ticks", 0);
            context.set(leaf, "didReset", false);
        }
        context.invoke(stepRoot, {root, dt, shareable || linked ? scope : Value{}});
        Result result{};
        for (std::size_t i = 1; i <= leafCount; ++i) {
            const auto leaf = context.get(leaves, i);
            result.ticks = std::max(result.ticks, static_cast<int>(context.get(leaf, "ticks").number()));
            result.reset = result.reset || context.get(leaf, "didReset").truth();
        }
        previous = true;
        for (const auto &bone : bones) {
            const auto &parentInput = samples[ids[bone.parent]];
            const auto &parent = bone.parentWritten ? output[bone.parent] : parentInput;
            const auto position = context.get(positions, bone.node);
            Pose local;
            if (position.truth()) {
                local = {readPosition(context, position),
                         readRotation(context, context.get(rotations, bone.node))};
            } else {
                const auto &animated = samples[ids[bone.node]];
                const auto inverse = parentInput.q.inverse();
                local = {inverse.rotate(animated.p - parentInput.p), inverse * animated.q};
            }
            output[bone.node] = compose(parent, local);
            require(finite(output[bone.node]), "non-finite IAS pose output");
        }
        return result;
    }

    const Pose &pose(Id id) const {
        return points ? points->output[id] : output[id];
    }
};

PhysicsState::PhysicsState() = default;
PhysicsState::~PhysicsState() = default;

void PhysicsState::configure(const Json &definitions, const std::unordered_set<std::string> &activeVariants,
                             std::size_t boneCount, const std::vector<std::string> &boneNames) {
    require(definitions.is_array() && boneCount <= 65536 &&
            (boneNames.empty() || boneNames.size() == boneCount), "invalid physics profiles or skeleton size");
    std::vector<std::unique_ptr<Profile>> next;
    std::vector<PhysicsIssue> issues;
    for (const auto &definition : definitions) {
        std::string variant;
        try {
            const auto fid = definition.find("fid");
            if (fid != definition.end() && !fid->is_null())
                variant = fid->get<std::string>();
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
            if (def.contains("links")) {
                for (const auto &link : array(def.at("links")))
                    require(link.is_array() && link.size() >= 4, "invalid strand link");
            }
            if (def.contains("dynamic")) {
                for (const auto &dynamic : array(def.at("dynamic")))
                    require(dynamic.is_array() && dynamic.size() >= 2, "invalid dynamic collider");
            }
            if (flag(def, "poseVersion")) {
                std::map<Id, std::vector<Id>> dependencies;
                for (const auto &rule : array(def.at("rules"))) {
                    if (!rule.contains("target")) continue;
                    const auto target = index(rule.at("target"), count);
                    for (const auto &driver : array(rule.at("inputs"))) {
                        dependencies[target].push_back(index(item(driver, 0), count));
                        dependencies[target].push_back(index(item(driver, 1), count));
                    }
                }
                std::map<Id, unsigned char> visiting, visited;
                std::function<void(Id)> visit = [&](Id node) {
                    if (visiting[node]) throw std::invalid_argument("cyclic garment driver");
                    if (visited[node]) return;
                    visiting[node] = 1;
                    for (const auto input : dependencies[node]) visit(input);
                    visiting[node] = 0;
                    visited[node] = 1;
                };
                for (const auto &[target, _] : dependencies) visit(target);
            }
            auto profile = std::make_unique<Profile>();
            profile->ids.resize(count + 1, absent);
            for (const auto &pair : array(definition.at("ids"))) {
                const auto local = index(item(pair, 0), count);
                require(profile->ids[local] == absent, "duplicate physics node mapping");
                profile->ids[local] = index(item(pair, 1), boneCount) - 1;
            }
            for (Id id = 1; id <= count; ++id)
                if (profile->ids[id] != absent)
                    profile->reads.push_back(id);
            for (const auto &row : array(def.at("localBones"))) {
                const auto id = index(item(row, 0), count);
                const auto parent = index(item(row, 1), count);
                require(profile->ids[id] != absent && profile->ids[parent] != absent, "missing physics output mapping");
                profile->writes.push_back(id);
            }
            auto checkInput = [&](const Json &id) {
                require(profile->ids[index(id, count)] != absent, "missing physics source mapping");
            };
            for (const auto &id : array(def.at("sources"))) checkInput(id);
            for (const auto &row : array(def.at("rules")))
                for (const auto &driver : array(row.at("inputs"))) {
                    checkInput(item(driver, 0));
                    checkInput(item(driver, 1));
                }
            for (const auto &row : array(def.at("cols"))) {
                checkInput(item(row, 0));
                checkInput(item(row, 1));
            }
            for (const auto &row : array(def.at("chains")))
                for (const auto &joint : array(row.at("j")))
                    for (const auto &id : array(item(joint, 0))) checkInput(id);

            profile->variant = variant;
            profile->definition = definition;
            profile->output.resize(count + 1);
            if (!motion_)
                motion_ = std::make_unique<SecondaryMotion>();
            profile->bind(*motion_, def, definition.value("parents", Json()), boneNames);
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
    if (motion_) {
        motion_->roots = {motion_->solver};
        motion_->sharedKeys.clear();
        motion_->linked = 0;
    }
    for (const auto &p : profiles_) {
        for (auto id : p->reads)
            sampleIndices_.push_back(p->ids[id]);
        motion_->roots.push_back(p->state);
        if (!p->points) {
            motion_->linked += p->linked;
            for (const auto &key : p->shareKeys)
                ++motion_->sharedKeys[key];
        }
    }
    if (motion_)
        motion_->context.collect(motion_->roots);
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

const PhysicsFrame &PhysicsState::step(const Poses &animated, const Pose &componentWorld, double skinScale,
                                       double amplitude, double dt, bool enabled) {
    std::fill(frame_.written.begin(), frame_.written.end(), 0);
    frame_.ticks = frame_.resets = 0;
    if (!enabled || profiles_.empty() || amplitude <= 0) {
        reset();
        return frame_;
    }
    require(animated.size() == frame_.poses.size(), "invalid physics pose size");
    require(std::isfinite(dt) && dt >= 0 && std::isfinite(skinScale) && skinScale > 0 &&
                std::isfinite(amplitude) && finite(componentWorld),
            "invalid physics frame");
    amplitude = std::min(amplitude, 3.0);
    const auto origin = componentWorld.p;
    const auto basis = componentWorld.q;
    const auto inverse = basis.inverse();
    const auto factor = 100 * skinScale;
    const bool restart = !hasOrigin_ || (origin - origin_).squared() > 90000 || scale_ != skinScale;
    origin_ = origin;
    scale_ = skinScale;
    hasOrigin_ = true;
    for (auto id : sampleIndices_) {
        const auto &anim = animated[id];
        require(finite(anim), "non-finite animated physics input");
        const auto point = origin + basis.rotate(anim.p);
        const auto turn = normalized(basis * anim.q);
        samples_[id] = {{-point.x / factor, point.y / factor, point.z / factor},
                        {turn.x, -turn.y, -turn.z, turn.w}};
    }
    const auto scope = motion_->scope();
    for (auto &profile : profiles_) {
        const auto result = profile->step(*motion_, samples_, dt, restart, scope);
        profile->restart = false;
        frame_.ticks += result.ticks;
        frame_.resets += result.reset;
        for (const auto id : profile->writes) {
            const auto global = profile->ids[id];
            const auto &o = profile->pose(id);
            const auto d = o.p - samples_[global].p;
            const auto point = Vec{-d.x, d.y, d.z} * factor;
            const auto rot = normalized(inverse * Quat{o.q.x, -o.q.y, -o.q.z, o.q.w});
            if (!finite({point, rot}) || point.squared() >= 62500 || std::abs(rot.w) > 1.001) {
                reset();
                throw std::runtime_error("Physics output diverged for variant " + profile->variant +
                                         " at node " + std::to_string(id));
            }
            const auto &base = animated[global];
            frame_.poses[global] = {base.p + inverse.rotate(point * amplitude),
                                    amplitude == 1 ? rot : scaleRotation(base.q, rot, amplitude)};
            frame_.written[global] = true;
        }
    }
    if (motion_->context.collectionDue())
        motion_->context.collect(motion_->roots);
    return frame_;
}

} // namespace ias::game
