#include "point_definition.hpp"

#include <cmath>
#include <limits>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <vector>

namespace ias::game {
namespace {

using Json = nlohmann::json;
constexpr Id maxEntries = 65536;
constexpr double missing = std::numeric_limits<double>::quiet_NaN();
const Json nullValue;

void require(bool condition, const char *reason) {
    if (!condition)
        throw std::invalid_argument(reason);
}

const Json &field(const Json &object, const char *key) {
    const auto found = object.find(key);
    return found == object.end() ? nullValue : *found;
}

const Json &slot(const Json &row, std::size_t offset) {
    return row.is_array() && offset < row.size() ? row[offset] : nullValue;
}

bool flag(const Json &value) {
    return !value.is_null() && (!value.is_boolean() || value.get<bool>());
}

const Json &array(const Json &value, std::size_t limit = maxEntries) {
    require(value.is_array() && value.size() <= limit, "invalid physics array");
    return value;
}

double number(const Json &value, double fallback = missing) {
    const auto result = value.is_number() ? value.get<double>() : value.is_null() ? fallback : missing;
    require(std::isfinite(result), "expected finite physics value");
    return result;
}

Id checkedId(double index, Id limit, Id lower = 1) {
    require(index >= lower && index <= limit && std::floor(index) == index, "physics index out of range");
    return static_cast<Id>(index);
}

Id id(const Json &value, Id limit, Id lower = 1) {
    return checkedId(number(value), limit, lower);
}

Vec vector(const Json &row, std::size_t start = 0) {
    return {number(slot(row, start)), number(slot(row, start + 1)), number(slot(row, start + 2))};
}

Quat quaternion(const Json &row) {
    require(array(row, 4).size() == 4, "invalid physics quaternion");
    return {number(row[0]), number(row[1]), number(row[2]), number(row[3])};
}

Rule parseRule(const Json &data, Id count, bool garment) {
    Rule rule{};
    const auto &inputs = array(data.at("inputs"), 2);
    require(!inputs.empty(), "missing physics rule inputs");
    for (const auto &row : inputs)
        rule.inputs.push_back({id(slot(row, 0), count), id(slot(row, 1), count), quaternion(slot(row, 2))});
    rule.influence = number(field(data, "influence"), 1);
    const auto &mode = field(data, "mode");
    rule.mode = flag(mode) ? static_cast<int>(id(mode, 3, 0)) : 0;
    const auto &axes = array(data.at("axes"), 3);
    require(axes.size() == 3, "invalid physics curve axes");
    for (std::size_t i = 0; i < axes.size(); ++i) {
        const auto &axis = axes[i];
        auto &curve = rule.curves[i];
        curve.first = number(slot(axis, 0));
        curve.second = inputs.size() == 2 ? number(slot(axis, 1)) : 1;
        curve.axis = inputs.size() == 2 ? id(slot(axis, 2), 3) - 1 : 0;
        curve.kind = garment && flag(slot(axis, 4)) ? id(slot(axis, 4), 4, 0) : 0;
        for (const auto &row : array(slot(axis, 3))) {
            const auto angle = number(slot(row, 0));
            require(curve.knots.empty() || angle > curve.knots.back().angle, "unsorted physics curve");
            curve.knots.push_back({angle, vector(row, 1), {}});
        }
        require(!curve.knots.empty(), "empty physics curve");
        if (curve.kind == 2 || curve.kind == 3) {
            const auto &slopes = array(slot(axis, 5));
            require(slopes.size() == curve.knots.size(), "missing physics curve tangents");
            for (std::size_t knot = 0; knot < slopes.size(); ++knot) {
                require(array(slopes[knot], 3).size() == 3, "invalid physics curve tangent");
                curve.knots[knot].tangent = vector(slopes[knot]);
            }
        }
    }
    return rule;
}

Joint parseJoint(const Json &row, Id count, Id colliderCount) {
    Joint joint{};
    const auto &owners = array(slot(row, 0), 1);
    require(owners.size() == 1, "invalid physics joint ownership");
    joint.node = id(owners[0], count);
    joint.stiffness = number(slot(row, 1));
    joint.damping = number(slot(row, 2));
    joint.cosine = number(slot(row, 3));
    joint.sine = number(slot(row, 4));
    joint.radius = number(slot(row, 5));
    const auto &contacts = slot(row, 6);
    if (flag(contacts)) {
        for (const auto &reference : array(contacts)) {
            // IAS accepts an otherwise valid profile with missing contacts.
            if (!reference.is_number())
                continue;
            const auto index = reference.get<double>();
            if (index >= 1 && index <= colliderCount && std::floor(index) == index)
                joint.contacts.push_back(static_cast<Id>(index) - 1);
        }
    }
    joint.hasDirection = flag(slot(row, 7));
    if (joint.hasDirection)
        joint.direction = vector(row, 7);
    const auto &limit = slot(row, 10);
    if (flag(limit)) {
        require(limit.is_string(), "invalid physics joint limit");
        joint.limit = limit == "HINGE" ? Limit::Hinge : Limit::Ellipse;
        joint.angleX = number(slot(row, 11));
        require(joint.angleX >= 0, "negative physics hinge angle");
        if (joint.limit == Limit::Ellipse)
            joint.angleY = number(slot(row, 12));
        joint.axis = vector(row, 13);
    }
    return joint;
}

std::vector<Bone> parseBones(const Json &data, Id count, Id ruleCount) {
    std::vector<Bone> bones;
    for (const auto &row : array(data, count)) {
        const auto &rest = slot(row, 2);
        const auto &rule = slot(row, 4);
        require(array(rest, 3).size() == 3 && slot(row, 5).is_string(), "invalid local physics bone");
        bones.push_back({id(slot(row, 0), count), id(slot(row, 1), count),
                         {vector(rest), quaternion(slot(row, 3))},
                         flag(rule) ? id(rule, ruleCount) : 0, flag(slot(row, 6))});
    }
    require(!bones.empty(), "empty physics hierarchy");
    return bones;
}

bool independentGarment(const Json &def, const Json &parents, const Solver &solver, Id count) {
    std::vector<const Bone *> locals(count + 1);
    std::vector<bool> sources(count + 1);
    std::vector<bool> targets(count + 1), drivers(count + 1), simulated(count + 1), particles(count + 1);
    for (auto source : solver.sources)
        sources[source] = true;
    for (const auto &bone : solver.bones)
        locals[bone.id] = &bone;
    std::size_t rule = 0;
    for (const auto &row : def.at("rules")) {
        const auto target = id(field(row, "target"), count);
        const auto *bone = locals[target];
        ++rule;
        if (!bone || bone->rule != rule || bone->passive || targets[target])
            return false;
        targets[target] = true;
        for (const auto &driver : solver.rules[rule - 1].inputs) {
            if (locals[driver.node] || locals[driver.parent])
                return false;
            require(sources[driver.node] && sources[driver.parent], "unknown garment input");
            drivers[driver.node] = drivers[driver.parent] = true;
        }
    }
    for (const auto &bone : solver.bones)
        if (bone.rule && !targets[bone.id])
            return false;

    const auto &order = array(def.at("poseChainOrder"));
    require(order.size() == solver.chains.size(), "missing garment chain schedule");
    std::vector<bool> staticColumns(solver.cols.size());
    for (std::size_t i = 0; i < solver.chains.size(); ++i) {
        if (id(order[i], static_cast<Id>(order.size())) != i + 1)
            return false;
        const auto &chain = solver.chains[i];
        if (chain.attach)
            simulated[chain.attach] = true;
        for (std::size_t j = 0; j < chain.joints.size(); ++j) {
            const auto &joint = chain.joints[j];
            simulated[joint.node] = true;
            if (j != 0 || chain.swing)
                particles[joint.node] = true;
            if (j != 0)
                for (auto collider : joint.contacts)
                    staticColumns[collider] = true;
        }
    }
    std::vector<bool> sweeps(count + 1);
    for (std::size_t i = 0; i < staticColumns.size(); ++i) {
        if (!staticColumns[i])
            continue;
        const auto &col = solver.cols[i];
        simulated[col.first] = simulated[col.second] = sweeps[col.first] = sweeps[col.second] = true;
    }
    std::vector<Id> visited(count + 1);
    Id walk = 0;
    // Analyze native ancestry through unsampled nodes before moving a
    // garment rule out of the full solver's same-tick dependency graph.
    const auto clear = [&](Id node, const std::vector<bool> &blocked, const std::vector<bool> *also = nullptr) {
        ++walk;
        while (node != 0) {
            if (blocked[node] || (also && (*also)[node]) || visited[node] == walk)
                return false;
            visited[node] = walk;
            const auto &data = slot(parents, node - 1);
            if (!data.is_number())
                return false;
            const auto parent = data.get<double>();
            if (parent < -1 || parent > count || std::floor(parent) != parent)
                return false;
            const auto next = parent <= 0 ? 0 : static_cast<Id>(parent);
            if (locals[node] && locals[node]->parent != next)
                return false;
            node = next;
        }
        return true;
    };
    for (Id node = 1; node <= count; ++node) {
        if ((drivers[node] && !clear(node, particles, &targets)) ||
            (targets[node] && !clear(node, particles)) ||
            (simulated[node] && !clear(node, targets)) ||
            (sweeps[node] && !clear(node, particles)))
            return false;
    }
    return true;
}

} // namespace

std::unique_ptr<Solver> bindPointDefinition(const Json &def, const Json &parents) {
    const auto &links = field(def, "links");
    const auto &tails = field(def, "tailRecovery");
    if ((flag(links) && !array(links).empty()) || flag(field(def, "dynamic")) ||
        flag(field(def, "contactSolver")) || flag(field(def, "shareable")) ||
        (flag(tails) && !array(tails).empty()))
        return nullptr;

    const Id count = id(def.at("count"), maxEntries);
    const auto &poseVersion = field(def, "poseVersion");
    const bool garment = !poseVersion.is_null();
    require(!garment || poseVersion == 2, "unsupported garment pose profile");
    const auto &version = field(def, "resourceVersion");
    const auto &revision = field(def, "revision");
    const auto resource = flag(version) ? id(version, 3) : garment ? 3 : flag(revision) ? id(revision, 3) : 1;
    require((resource == 3) == garment, "unsupported physics resource version");

    const auto &chains = array(def.at("chains"));
    for (const auto &row : chains) {
        const auto segmentStart = checkedId(number(field(row, "segment_start"), 1), maxEntries);
        const auto segmentCount = checkedId(number(field(row, "segment_count"), 0), maxEntries, 0);
        const auto &joints = array(row.at("j"));
        require(segmentCount == 0 || segmentStart + segmentCount <= joints.size(), "invalid physics segment range");
        if (segmentCount || (!flag(links) && flag(field(row, "shareKey"))))
            return nullptr;
    }

    auto solver = std::make_unique<Solver>(count);
    solver->fixed = number(field(def, "fixed_dt"), 1. / 60);
    require(solver->fixed >= 1. / 240 - 1.e-9 && solver->fixed <= 1. / 15 + 1.e-8, "invalid physics fixed step");
    for (const auto &source : array(def.at("sources")))
        solver->sources.push_back(id(source, count));
    for (const auto &rule : array(def.at("rules"))) {
        if (garment && flag(field(rule, "physical")))
            return nullptr;
        solver->rules.push_back(parseRule(rule, count, garment));
    }
    solver->bones = parseBones(def.at("localBones"), count, static_cast<Id>(solver->rules.size()));
    for (const auto &row : array(def.at("cols"))) {
        Collider col{};
        col.first = id(slot(row, 0), count);
        col.second = id(slot(row, 1), count);
        col.a = vector(row, 2);
        col.b = vector(row, 5);
        col.radius = number(slot(row, 8));
        col.type = static_cast<int>(id(slot(row, 9), 2, 0));
        col.inside = flag(slot(row, 10));
        require(col.type != 2 || col.b.squared() >= 1.e-14, "zero physics plane normal");
        solver->cols.push_back(col);
    }
    for (const auto &row : chains) {
        Chain chain{};
        chain.swing = flag(field(row, "root_swing"));
        chain.bend = flag(field(row, "bend"));
        const auto &attach = field(row, "attach");
        if (flag(attach))
            chain.attach = id(attach, count);
        const auto &force = array(row.at("force"), 3);
        require(force.size() == 3, "invalid physics chain force");
        chain.force = vector(force);
        const auto &joints = array(row.at("j"));
        require(joints.size() >= 2, "short physics chain");
        for (const auto &joint : joints)
            chain.joints.push_back(parseJoint(joint, count, static_cast<Id>(solver->cols.size())));
        solver->chains.push_back(std::move(chain));
    }
    require(!solver->chains.empty() || !solver->rules.empty(), "empty physics profile");
    if (garment && !independentGarment(def, parents, *solver, count))
        return nullptr;
    solver->prepare();
    return solver;
}

} // namespace ias::game
