#include "../../native/game/physics.hpp"

#include <cmath>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <stdexcept>

using Json = nlohmann::json;
using namespace ias;
using namespace ias::game;

static void check(bool ok, const char *message) {
    if (!ok)
        throw std::runtime_error(message);
}

static Json bone(Id id, Id parent, double distance, unsigned rule = 0, bool passive = false) {
    return Json::array({id, parent, {0, 0, distance}, {0, 0, 0, 1},
                        rule ? Json(rule) : Json(false), "bone", passive});
}

static Json joint(Id id) {
    return Json::array({Json::array({id}), .08, .2, .5, std::sqrt(.75), .012, Json::array()});
}

static Json strand(const char *variant, Id first, Id second, double fixed = 1.0 / 60) {
    Json chain = {
        {"force", {0, .0001, -.0005}},
        {"bend", true},
        {"j", {joint(1), joint(2), joint(3)}}
    };
    Json definition = {
        {"count", 3}, {"fixed_dt", fixed}, {"sources", {1}},
        {"rules", Json::array()}, {"cols", Json::array()}, {"chains", Json::array({chain})},
        {"localBones", {bone(2, 1, -.2), bone(3, 2, -.2)}}
    };
    return {
        {"fid", variant},
        {"definition", std::move(definition)},
        {"ids", {{1, 1}, {2, first}, {3, second}}},
        {"parents", {0, 1, 2}}
    };
}

static void testFrames() {
    PhysicsState all, changed;
    Json definitions = {strand("a", 2, 3, 1.0 / 120), strand("b", 4, 5)};
    all.configure(definitions, {"a", "b"}, 5);
    changed.configure(definitions, {"a", "b"}, 5);
    check(all.issues().empty() && changed.issues().empty(), "ordinary profiles rejected");
    Poses bones = {{{0, 0, 120}, {}}, {{0, 0, 100}, {}}, {{0, 0, 80}, {}},
                   {{0, 0, 100}, {}}, {{0, 0, 80}, {}}};
    Pose component = {{100000, 75200, 0}, {}};
    unsigned ticks = 0, resets = 0, toggledResets = 0;
    for (unsigned i = 0; i <= 120; ++i) {
        component.p.x += .025 * i;
        if (i == 40)
            changed.configure(definitions, {"a"}, 5);
        if (i == 80)
            changed.configure(definitions, {"a", "b"}, 5);
        const double dt = i == 0 ? 0 : 1.0 / 120;
        const auto &a = all.step(bones, component, 0, 1, .65, dt);
        const auto &b = changed.step(bones, component, 0, 1, .65, dt);
        ticks += a.ticks;
        resets += a.resets;
        toggledResets += b.resets;
        check(!b.written[0] && b.written[1] && b.written[2], "incorrect bone ownership");
        check(static_cast<bool>(b.written[3]) == (i < 40 || i >= 80), "inactive variant writes");
        check((a.poses[1].p - b.poses[1].p).squared() < 1.e-16, "unrelated variant reset");
        check(std::abs(a.poses[1].p.x) < 3 && std::abs(a.poses[1].p.z - 100) < 1, "incorrect unit transform");
    }
    check(ticks == 182 && resets == 2 && toggledResets == 3, "incorrect independent profile clocks");
    const auto initial = all.step(bones, component, 0, 1, .65, 0).poses[1].p;
    const auto &adjusted = all.step(bones, component, 0, 1, .4, 0);
    check(!adjusted.resets && (initial - adjusted.poses[1].p).squared() < 1.e-16, "inertia change teleported a bone");
    const auto &disabled = all.step(bones, component, 0, 1, .4, 0, false);
    check(!disabled.written[1], "disabled physics wrote pose");
    check(all.step(bones, component, 0, 1, .4, 0).resets == 2, "re-enable must reset clock");
    component.p.x += 301;
    check(all.step(bones, component, 0, 1, .4, 0).resets == 2, "world teleport must reset clock");
}

static void testGarment() {
    PhysicsState state;
    for (unsigned kind = 0; kind < 5; ++kind) {
        const Json flat = {{-90, 0, 0, 0}, {90, 0, 0, 0}};
        const Json axes = {
            {1, 1, 1, {{-90, -90, 0, 0}, {90, 90, 0, 0}}, kind, {{1, 0, 0}, {1, 0, 0}}},
            {1, 1, 2, flat}, {1, 1, 3, flat}
        };
        const Json rule = {{"target", 3}, {"physical", false}, {"inputs", {{2, 1, {0, 0, 0, 1}}}},
                           {"mode", 2}, {"influence", 1.0}, {"axes", axes}};
        const Json definition = {{"count", 4}, {"poseVersion", 2}, {"poseChainOrder", Json::array()},
                                 {"sources", {1, 2}}, {"chains", Json::array()}, {"cols", Json::array()},
                                 {"rules", {rule}}, {"localBones", {bone(3, 1, -.1, 1), bone(4, 3, -.2, 0, true)}}};
        const Json profile = {{"definition", definition}, {"parents", {0, 1, 1, 3}},
                              {"ids", {{1, 1}, {2, 2}, {3, 3}, {4, 4}}}};
        state.configure(Json::array({profile}), {}, 4);
        check(state.active() && state.issues().empty(), "garment curves unsupported");
        constexpr double tilt = .7071067811865475244;
        const Poses animated = {{{0, 0, 0}, {}}, {{0, 0, 0}, {tilt, 0, 0, tilt}},
                                {{0, 0, -10}, {}}, {{0, 0, -30}, {}}};
        const auto &sample = state.step(animated, {}, 0, 1, .65, 1.0 / 60);
        check(sample.written[2] && sample.written[3], "garment failed to publish");
        check(std::abs(sample.poses[2].q.x - tilt) < 1.e-8, "garment rule rotation mismatch");
        check(std::abs(sample.poses[3].p.y - 20) < 1.e-8, "passive bone did not follow garment rotation");
    }
}

static void testDependentGarment() {
    PhysicsState state;
    const Json flat = {{-180, 0, 0, 0}, {180, 0, 0, 0}};
    const Json axes = {
        {1, 1, 1, {{-180, -180, 0, 0}, {180, 180, 0, 0}}},
        {1, 1, 2, flat}, {1, 1, 3, flat}
    };
    const Json rule = {{"target", 3}, {"physical", true}, {"inputs", {{2, 1, {0, 0, 0, 1}}}},
                       {"mode", 2}, {"influence", .5}, {"axes", axes}};
    Json dependent = rule;
    dependent["target"] = 4;
    dependent["inputs"][0][0] = 3;
    const Json definition = {{"count", 5}, {"poseVersion", 2}, {"poseChainOrder", Json::array()},
                             {"sources", {1, 2}}, {"chains", Json::array()}, {"cols", Json::array()},
                             {"rules", {rule, dependent}},
                             {"localBones", {bone(3, 1, -.1, 1), bone(4, 1, -.1, 2), bone(5, 4, -.2)}}};
    Json profile = {{"definition", definition}, {"parents", {0, 1, 1, 1, 4}},
                    {"ids", {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}}}};
    state.configure(Json::array({profile}), {}, 5);
    check(state.active() && state.issues().empty(), "valid dependent garment was rejected");
    constexpr double tilt = .7071067811865475244;
    const Poses animated = {{{0, 0, 0}, {}}, {{0, 0, 0}, {tilt, 0, 0, tilt}},
                            {{0, 0, -10}, {}}, {{0, 0, -10}, {}}, {{0, 0, -30}, {}}};
    const auto &frame = state.step(animated, {}, 0, 1, .65, 1.0 / 60);
    check(frame.ticks == 0 && frame.resets == 0 && frame.written[2] && frame.written[3],
          "rule-only profiles must not advance physics");
    check(std::abs(frame.poses[2].q.x - .3826834323650898) < 1.e-8, "first guided adjustment mismatch");
    check(std::abs(frame.poses[3].q.x - .1950903220161283) < 1.e-8, "dependent guided adjustment mismatch");
    profile["definition"]["rules"][0]["inputs"][0][0] = 4;
    state.configure(Json::array({profile}), {}, 5);
    check(!state.active() && state.issues().size() == 1 &&
              state.issues()[0].reason.find("cyclic") != std::string::npos, "cyclic rule passed validation");
}

static void testUnsupported() {
    PhysicsState state;
    Json valid = strand("a", 2, 3);
    Json swept = strand("swept", 2, 3), linked = strand("linked", 2, 3), dynamic = strand("dynamic", 2, 3);
    swept["definition"]["chains"][0]["segment_count"] = 2;
    linked["definition"]["links"] = Json::array({Json::array()});
    dynamic["definition"]["dynamic"] = Json::array({Json::array()});
    Json corrupt = strand("corrupt", 2, 3);
    corrupt["ids"][2][1] = 90;
    const Json definitions = {valid, swept, linked, dynamic, corrupt};
    state.configure(definitions, {"a"}, 3);
    check(state.issues().empty(), "inactive profiles reported as errors");
    state.configure(definitions, {"a", "swept", "linked", "dynamic", "corrupt"}, 3);
    check(state.active() && state.issues().size() == 4, "unsupported physics silently accepted");
    check(state.issues()[0].variant == "swept" && state.issues()[0].reason.find("swept") != std::string::npos,
          "unsupported issue lacks variant and reason");
}

int main(int argc, char **argv) {
    try {
        testFrames();
        testGarment();
        testDependentGarment();
        testUnsupported();
        std::cout << "PASS native physics clocks, translation inertia, profile reuse, garment curves, and rejection\n";
        for (int i = 1; i < argc; ++i) {
            std::ifstream input(argv[i]);
            const auto avatar = Json::parse(input);
            const auto &profiles = avatar.at("profiles");
            std::unordered_set<std::string> active;
            for (const auto &p : profiles)
                active.insert(p.value("fid", std::string{}));
            PhysicsState state;
            state.configure(profiles, active, avatar.at("bones").size());
            std::cout << argv[i] << ": " << profiles.size() - state.issues().size() << " supported of "
                      << profiles.size() << '\n';
            for (const auto &problem : state.issues())
                std::cout << "  " << problem.variant << ": " << problem.reason << '\n';
        }
    } catch (const std::exception &e) {
        std::cerr << "Native physics test failed: " << e.what() << '\n';
        return 1;
    }
}
