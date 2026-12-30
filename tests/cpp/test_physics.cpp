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
static void checkBound(const PhysicsState &state) {
    if (!state.issues().empty())
        throw std::runtime_error(state.issues().front().reason);
    check(state.active(), "no active physics profile");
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
        const auto &a = all.step(bones, component, 1, .65, dt);
        const auto &b = changed.step(bones, component, 1, .65, dt);
        ticks += a.ticks;
        resets += a.resets;
        toggledResets += b.resets;
        check(!b.written[0] && b.written[1] && b.written[2], "incorrect bone ownership");
        check(static_cast<bool>(b.written[3]) == (i < 40 || i >= 80), "inactive variant writes");
        check((a.poses[1].p - b.poses[1].p).squared() < 1.e-16, "unrelated variant reset");
        check(std::abs(a.poses[1].p.x) < 3 && std::abs(a.poses[1].p.z - 100) < 1, "incorrect unit transform");
    }
    check(ticks == 182 && resets == 2 && toggledResets == 3, "incorrect independent profile clocks");
    const auto &adjusted = all.step(bones, component, 1, .4, 0);
    check(!adjusted.resets, "amplitude change reset a running simulation");
    const auto &disabled = all.step(bones, component, 1, .4, 0, false);
    check(!disabled.written[1], "disabled physics wrote pose");
    check(all.step(bones, component, 1, .4, 0).resets == 2, "re-enable must reset clock");
    component.p.x += 301;
    check(all.step(bones, component, 1, .4, 0).resets == 2, "world teleport must reset clock");
}

static void testPhysicsAmplitude() {
    for (const bool moving : {false, true}) {
        PhysicsState reference, adjusted;
        const auto definitions = Json::array({strand("strand", 2, 3)});
        reference.configure(definitions, {"strand"}, 3);
        adjusted.configure(definitions, {"strand"}, 3);
        const Poses bones = {{{0, 0, 120}, {}}, {{0, 0, 100}, {}}, {{0, 0, 80}, {}}};
        Pose component = {{100000, 75200, 0}, {}};
        double peak = 0;
        for (int frame = 0; frame <= 120; ++frame) {
            if (moving)
                component.p.x = 100000 + 5 * std::sin(frame * .15);
            const double dt = frame == 0 ? 0 : 1. / 60;
            const double amplitude = frame < 60 ? .65 : 3.;
            const auto &raw = reference.step(bones, component, 1, 1, dt);
            const auto &scaled = adjusted.step(bones, component, 1, amplitude, dt);
            check(scaled.ticks == raw.ticks && scaled.resets == raw.resets, "amplitude changed the solver clock");
            for (std::size_t bone = 1; bone < bones.size(); ++bone) {
                check(raw.written[bone] && scaled.written[bone], "solver lost output");
                const auto delta = raw.poses[bone].p - bones[bone].p;
                peak = std::max(peak, delta.squared());
                check((scaled.poses[bone].p - bones[bone].p - delta * amplitude).squared() < 1.e-16,
                      "amplitude did not scale position relative to animation");
                auto angle = [](Quat q) {
                    return 2 * std::atan2(std::sqrt(Vec{q.x, q.y, q.z}.squared()), std::abs(q.w));
                };
                check(std::abs(angle(scaled.poses[bone].q) - angle(raw.poses[bone].q) * amplitude) < 1.e-9,
                      "amplitude did not scale rotation relative to animation");
            }
        }
        check(peak > 1.e-5, "test did not excite the physics strand");
        const auto &zero = adjusted.step(bones, component, 1, 0, 1. / 60);
        check(!zero.written[1] && !zero.written[2] && !zero.ticks, "0% still applied physics");
        check(adjusted.step(bones, component, 1, 1, 0).resets == 1, "physics resumed with stale motion history");
    }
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
        checkBound(state);
        constexpr double tilt = .7071067811865475244;
        const Poses animated = {{{0, 0, 0}, {}}, {{0, 0, 0}, {tilt, 0, 0, tilt}},
                                {{0, 0, -10}, {}}, {{0, 0, -30}, {}}};
        const auto &sample = state.step(animated, {}, 1, 1, 1.0 / 60);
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
    const auto &frame = state.step(animated, {}, 1, 1, 1.0 / 60);
    check(frame.ticks == 0 && frame.resets == 0 && frame.written[2] && frame.written[3],
          "rule-only profiles must not advance physics");
    check(std::abs(frame.poses[2].q.x - .3826834323650898) < 1.e-8, "first guided adjustment mismatch");
    check(std::abs(frame.poses[3].q.x - .1950903220161283) < 1.e-8, "dependent guided adjustment mismatch");
    profile["definition"]["rules"][0]["inputs"][0][0] = 4;
    state.configure(Json::array({profile}), {}, 5);
    check(!state.active() && state.issues().size() == 1 &&
              state.issues()[0].reason.find("cyclic") != std::string::npos, "cyclic rule passed validation");
}

static void testGuidedPhysics() {
    const Json flat = {{-90, 0, 0, 0}, {90, 0, 0, 0}};
    const Json axes = {{1, 1, 1, {{-90, -90, 0, 0}, {90, 90, 0, 0}}}, {1, 1, 2, flat}, {1, 1, 3, flat}};
    auto driver = [&](Id target, Id source) {
        return Json{{"target", target}, {"physical", true}, {"inputs", {{source, 1, {0, 0, 0, 1}}}},
                    {"mode", 2}, {"influence", .6}, {"axes", axes}};
    };
    auto particle = [](Id id) {
        return Json::array({Json::array({id}), .08, .2, .4, std::sqrt(.84), .015, Json::array()});
    };
    const Json first = {{"force", {.0002, .002, -.0005}}, {"j", {particle(1), particle(2), particle(3)}}};
    const Json second = {{"force", {-.0003, -.001, -.0005}}, {"j", {particle(1), particle(4), particle(5)}}};
    auto offset = bone(4, 1, -.2, 1);
    offset[2][0] = .05;
    // The guide on joint 4 reads this tick's joint 2. Joint 6 reads the
    // displayed, interpolated joint 5. Authored and execution order differ.
    const Json definition = {{"count", 6}, {"poseVersion", 2}, {"poseChainOrder", {2, 1}}, {"sources", {1}},
                             {"chains", {second, first}}, {"rules", {driver(4, 2), driver(6, 5)}},
                             {"cols", Json::array()}, {"localBones", {bone(2, 1, -.2), bone(3, 2, -.2),
                                 offset, bone(5, 4, -.2), bone(6, 5, -.1, 2)}}};
    const Json profile = {{"definition", definition}, {"parents", {0, 1, 2, 1, 4, 5}},
                          {"ids", {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}}}};
    PhysicsState state;
    state.configure(Json::array({profile}), {}, 6);
    check(state.active() && state.issues().empty(), "same-tick garment drivers were rejected");
    Poses animated = {{{0, 0, 0}, {}}, {{0, 0, -20}, {}}, {{0, 0, -40}, {}},
                      {{-5, 0, -20}, {}}, {{-5, 0, -40}, {}}, {{-5, 0, -50}, {}}};
    constexpr double rates[] = {1. / 144, 1. / 60, 1. / 30, 1. / 120};
    for (int i = 0; i <= 120; ++i) {
        const double turn = .15 * std::sin(i / 13.);
        animated[0] = {{-1.5 * std::sin(i / 9.), 0, 0}, {std::sin(turn), 0, 0, std::cos(turn)}};
        const auto &frame = state.step(animated, {}, 1, 1, rates[i % 4]);
        check(frame.resets == (i == 0 ? 1 : 0) && frame.written[3] && frame.written[5], "guided strands lost their clock");
        if (i == 120) {
            // Lua reference at a display-only frame following this input sequence.
            const auto &driven = frame.poses[3];
            const auto &observed = frame.poses[5];
            check(frame.ticks == 0 && (driven.p - Vec{-5.657260509862187, .07087353555717163, -20.091899976226879}).squared() < 1.e-14,
                  "guided spring did not use the simulated driver");
            check((observed.p - Vec{-5.813802108575383, 2.154320769663982, -50.019057247684617}).squared() < 1.e-14 &&
                      std::abs(observed.q.x - .038243199246156649) < 1.e-9,
                  "garment finishing rule did not observe the display clock");
        }
    }
}

// The reference rows below come from IAS 2.2.1's Lua bindProfile run
// with the same version-1 definitions and the 121-frame input sequence.
static void testCoupledPhases() {
    enum class Mode { Link, Width, Sphere };
    struct Case {
        Mode mode;
        bool commonRoot;
        double x, y, z, qx, qy, qz, qw;
    };
    constexpr Case cases[] = {
        {Mode::Link, true, .012346698023341559, -.0016521865209613896, -.1999837867514126,
            -7.9465569322196658e-05, -5.6150970359491086e-05, 0, .99999999526614602},
        {Mode::Link, false, .013275930736257935, -.0016485499581023843, -.199972659512926,
            -9.9061559559099027e-05, -.00012477789815571564, 0, .99999998730864181},
        {Mode::Width, true, 0.011182261253939185, 0.0011100096397343535, -0.19999542269277928,
            -2.6151155871027959e-05, -0.0019181678663591907, -0.053574904489768177, 0.99856199084336561},
        {Mode::Width, false, 0.012356851540783594, 0.00099928919873850785, -0.19998802046211103,
            6.2213024964319602e-05, -0.00014965993796705701, -0.049254054878162472, 0.99878626933368564},
        {Mode::Sphere, true, -0.0032504925313038974, 0.0026597897053082555, -0.1995152512931552,
            -0.003661240491953694, -0.034811231078524421, 0, 0.99938719899189099},
        {Mode::Sphere, false, -5.9441816310993115e-05, 0.002172394287219586, -0.1997139137246394,
            -0.0024898588984862136, -0.027185536475492204, 0, 0.99962730415350565},
    };
    for (const auto &row : cases) {
        const auto parent = row.commonRoot ? 1 : 4;
        auto jointRow = [](Id id) {
            return Json::array({Json::array({id}), .08, .2, .4, std::sqrt(.84), .015, Json::array()});
        };
        const Json a = {{"force", {0, .0001, -.0005}}, {"j", {jointRow(1), jointRow(2), jointRow(3)}}};
        const Json b = {{"force", {.0003, -.0004, -.0005}}, {"j", {jointRow(parent), jointRow(5), jointRow(6)}}};
        auto across = bone(5, parent, -.2);
        across[2][0] = row.commonRoot ? .05 : 0.;
        Json def = {{"count", 6}, {"sources", {1, 4}}, {"chains", {a, b}},
                    {"rules", Json::array()}, {"cols", Json::array()},
                    {"localBones", {bone(2, 1, -.2), bone(3, 2, -.2), across, bone(6, 5, -.2)}}};
        if (row.mode == Mode::Sphere) {
            def["cols"] = {{2, 2, 0, 0, 0, 0, 0, 0, .065, 0}};
            def["dynamic"] = {{1, {5, 6}}};
        } else {
            def["links"] = {{1, 2, .65, .04, row.mode == Mode::Width, Json::array()}};
        }
        Json profile = {{"definition", def}, {"parents", {0, 1, 2, 0, parent, 5}},
                        {"ids", {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}}}};
        PhysicsState state;
        state.configure(Json::array({profile}), {}, 6);
        check(state.active() && state.issues().empty(), "valid coupled profile rejected");
        Poses animated = {{{0, 0, 0}, {}}, {{0, 0, -20}, {}}, {{0, 0, -40}, {}},
                          {{-5, 0, 0}, {}}, {{-5, 0, -20}, {}}, {{-5, 0, -40}, {}}};
        constexpr double rates[] = {1. / 144, 1. / 60, 1. / 30, 1. / 120};
        for (int i = 0; i <= 120; ++i) {
            animated[0].p.x = -1.5 * std::sin(i / 9.);
            animated[3].p.x = -5 + 1.2 * std::sin(i / 7.);
            const auto &v = state.step(animated, {}, 1, 1, rates[i % 4]);
            check(v.resets == (i == 0 ? 1 : 0) && v.written[1] && v.written[5],
                  "coupled profile lost its phase or particle outputs");
            if (i == 120) {
                const auto t = v.poses[1];
                check((t.p - Vec{-100 * row.x, 100 * row.y, 100 * row.z}).squared() < 1.e-14,
                      "coupled particle diverges from Lua");
                check(std::abs(t.q.x - row.qx) + std::abs(t.q.y + row.qy) +
                          std::abs(t.q.z + row.qz) + std::abs(t.q.w - row.qw) < 1.e-8,
                      "coupled orientation diverges from Lua");
            }
        }
        if (row.mode == Mode::Link && row.commonRoot) {
            // The embedded reference path creates a shared scope and rewrites
            // every input row on every frame. Keep it alive long enough to
            // catch Lua stack growth that a short visual test would miss.
            for (int i = 0; i < 12000; ++i) {
                const auto &stable = state.step(animated, {}, 1, 1, 1.0 / 60);
                check(stable.written[1] && stable.written[5], "long-running linked profile lost output");
            }
        }
    }
}

static void testSweptContacts() {
    struct Sample {
        bool capsule, segment;
        Vec early, final;
    };
    // Read at an active sweep and a later display-only frame. The capsule
    // is offset from the mount, so rotating it follows a curved sweep.
    constexpr Sample cases[] = {
        {false, true, {-.26497964216557252, -.1334399773134923, -.39308852989355314},
                      {.30219818354042194, .15473418057500243, -.37120701939734269}},
        {true, false, {-.11815295015370508, -.058933878937225508, -.47870839518081731},
                      {.029922801076822034, .042417021189332535, -.49761163943771591}},
        {true, true, {-.14729534810369665, -.045010896471635191, -.47156258550467167},
                     {.033038130311630394, .063568359864458621, -.4952099966711665}},
    };
    for (const auto &sample : cases) {
        const Json root = {{1}, .08, .2, -1, 0, .022, Json::array()};
        const Json tip = {{2}, .08, .2, -1, 0, .015, {1}};
        const Json chain = {{"force", {0, .00003, 0}}, {"j", {root, tip}}, {"segment_count", sample.segment ? 1 : 0}};
        const Json collider = sample.capsule ? Json{3, 3, 0, 0, -.4, 0, .02, -.5, .04, 1} :
                                               Json{3, 3, 0, 0, -.19, 0, 0, -.19, .04, 0};
        const Json def = {{"count", 3}, {"sources", {1, 3}}, {"chains", {chain}}, {"rules", Json::array()},
                          {"cols", {collider}}, {"contactSolver", true}, {"localBones", {bone(2, 1, -.5)}}};
        const Json profile = {{"definition", def}, {"parents", {0, 1, 0}}, {"ids", {{1, 1}, {2, 2}, {3, 3}}}};
        PhysicsState state;
        state.configure(Json::array({profile}), {}, 3);
        check(state.active() && state.issues().empty(), "valid single-mask swept profile rejected");
        Poses animated = {{{0, 0, 0}, {}}, {{0, 0, -50}, {}}, {{35, 0, 0}, {}}};
        constexpr double rates[] = {1. / 144, 1. / 60, 1. / 30, 1. / 120};
        for (int i = 0; i <= 120; ++i) {
            animated[0].p = {-2.5 * std::sin(i / 13.), 1.7 * std::sin(i / 19.), 0};
            const double turn = .25 * std::sin(i / 7.);
            animated[2] = {{-35 * std::cos(i / 4.), 1.8 * std::cos(i / 13.), sample.capsule ? -12. : 0.},
                           {0, -std::sin(turn), 0, std::cos(turn)}};
            const auto &frame = state.step(animated, {}, 1, 1, rates[i % 4]);
            check(frame.resets == (i == 0 ? 1 : 0) && frame.written[1], "swept profile lost particle output");
            if (i == 6 || i == 120) {
                const auto reference = i == 6 ? sample.early : sample.final;
                const auto expected = Vec{-reference.x, reference.y, reference.z} * 100;
                check(frame.ticks == (i == 6 ? 2 : 0) && (frame.poses[1].p - expected).squared() < 1.e-14,
                      "swept contact, velocity transfer, or display correction diverged from Lua");
            }
        }
    }
}

static void testDirectGarment() {
    // Independent V2 roots plus a compact capsule enter the direct guided
    // solver. Check both a catch-up frame and a display-only frame against
    // the IAS 2.2.1 Lua reference.
    auto unconstrained = [](Id id) {
        return Json::array({Json::array({id}), .08, .2, -1, 0, .015, Json::array()});
    };
    const Json first = {{"force", {0, .0001, -.0005}},
                        {"j", {unconstrained(1), unconstrained(2), unconstrained(3)}}};
    const Json second = {{"force", {.0003, -.0004, -.0005}},
                         {"j", {unconstrained(4), unconstrained(5), unconstrained(6)}}};
    const Json definition = {
        {"count", 6}, {"sources", {1, 4}}, {"poseVersion", 2}, {"poseChainOrder", {1, 2}},
        {"chains", {first, second}}, {"rules", Json::array()},
        {"cols", {{2, 3, 0, 0, 0, 0, 0, 0, .045, 1},
                  {4, 4, -.025, 0, -.21, -.025, 0, -.4, .035, 1}}},
        {"dynamic", {{1, {5, 6}, {2}}}}, {"tailRecovery", {1, 2}},
        {"localBones", {bone(2, 1, -.2), bone(3, 2, -.2), bone(5, 4, -.2), bone(6, 5, -.2)}}
    };
    const Json descriptor = {{"definition", definition}, {"parents", {0, 1, 2, 0, 4, 5}},
                             {"ids", {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}}}};
    PhysicsState state;
    state.configure(Json::array({descriptor}), {}, 6);
    checkBound(state);
    Poses animated = {{{0, 0, 0}, {}}, {{0, 0, -20}, {}}, {{0, 0, -40}, {}},
                      {{-5, 0, 0}, {}}, {{-5, 0, -20}, {}}, {{-5, 0, -40}, {}}};
    constexpr double rates[] = {1. / 144, 1. / 60, 1. / 30, 1. / 120};
    for (int i = 0; i <= 120; ++i) {
        animated[0].p.x = -1.5 * std::sin(i / 9.);
        animated[3].p.x = -5 + 1.2 * std::sin(i / 7.);
        const auto &v = state.step(animated, {}, 1, 1, rates[i % 4]);
        check(v.resets == (i == 0 ? 1 : 0) && v.written[1] && v.written[5],
              "direct garment lost its clock or particle output");
        if (i == 6 || i == 120) {
            const auto pose = v.poses[5];
            const Vec expected = i == 6 ? Vec{-4.5915935297262696, -.40447044487392569, -39.990171550764082} :
                Vec{-6.7125638432564578, -.45962772573807842, -39.988455582018751};
            const double x = i == 6 ? -.00012622709286184676 : -.00031852671822441822;
            const double y = i == 6 ? .00039567556083435851 : .00030335594990530898;
            check(v.ticks == (i == 6 ? 2 : 0) && (pose.p - expected).squared() < 1.e-14 &&
                  std::abs(pose.q.x - x) + std::abs(pose.q.y - y) < 1.e-9,
                  "direct garment display diverges from Lua");
        }
    }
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
    check(state.active() && state.issues().size() == 3, "invalid physics profiles were not rejected");
}

int main(int argc, char **argv) {
    try {
        testFrames();
        testPhysicsAmplitude();
        testGarment();
        testDependentGarment();
        testGuidedPhysics();
        testCoupledPhases();
        testSweptContacts();
        testDirectGarment();
        testUnsupported();
        std::cout << "PASS native physics clocks, physics amplitude, profile reuse, garment curves, coupled strands and dynamic spheres, and rejection\n";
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
