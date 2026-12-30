#include "secondary_direct.hpp"

#include "secondary_frame.hpp"
#include "secondary_value.hpp"
#include "../solver.h"

#include <algorithm>
#include <stdexcept>

namespace ias::game::secondary {
namespace {

Value profile(Context &context, Value solver) {
    return context.rawGet(context.get(solver, "profiles"), 1);
}

bool flag(Context &context, Value table, const char *key) {
    return context.get(table, key).truth();
}

Vec point(Context &context, Value row) {
    if (const auto *value = context.inlinePrefix(row, 3))
        return {value[0].number(), value[1].number(), value[2].number()};
    return {context.rawGet(row, 1).number(), context.rawGet(row, 2).number(), context.rawGet(row, 3).number()};
}

void setPoint(Context &context, Value row, Vec point) {
    context.writeNumericPrefix<3>(row, {point.x, point.y, point.z});
}

struct DirectCallbacks {
    Value borrow, colliders, integrate, resolvePoints, writeOverrides, prepareLinks, solveIslands, solveStrips,
        saveComponent, tailWeight, edgeFrame, fitChain, recoverTails, rememberDynamic;
};

Value sampleTargets(Context &context, Value solver, Value raw, Value p) {
    const auto garment = context.get(solver, "garment");
    return context.invoke(context.get(garment, "targets"), {raw, p})[0];
}

bool tryBorrow(Context &context, const DirectCallbacks &callbacks, Value p, Value targets,
               Value over, Value reset) {
    if (!flag(context, p, "bucket") && !flag(context, p, "borrowable"))
        return false;
    context.invoke(callbacks.borrow, {p, targets, over, reset});
    return flag(context, context.get(p, "directGroup"), "borrowed");
}

void save(Context &context, const DirectCallbacks &callbacks, Value p, bool fixed) {
    const auto group = context.get(p, "directGroup");
    if (group.truth() && flag(context, group, "record")) {
        if (fixed)
            context.invoke(callbacks.saveComponent, {group, context.get(p, "saveTick")});
        else
            context.invoke(callbacks.saveComponent, {group});
    }
}

Row directStep(Context &context, const DirectCallbacks &callbacks, const Row &args) {
    const auto solver = args[0], raw = args[1], reset = args[2];
    const auto p = profile(context, solver), targets = sampleTargets(context, solver, raw, p);
    context.set(p, "targets", targets);
    const auto over = context.get(solver, "overrides");
    if (tryBorrow(context, callbacks, p, targets, over, reset))
        return {reset.truth() ? over : context.get(solver, "direct")};

    context.invoke(callbacks.colliders, {p, raw});
    const auto order = context.get(p, "order"), chains = context.get(p, "chains");
    const auto count = static_cast<int>(context.length(chains));
    for (int n = 1; n <= count; ++n) {
        const auto chain = context.rawGet(order, n), states = context.rawGet(chains, n);
        context.set(states, "garmentFrames", targets);
        context.invoke(callbacks.integrate, {chain, states, targets, over, reset});
        context.invoke(callbacks.resolvePoints, {chain, states, p, reset});
        if (reset.truth())
            context.invoke(callbacks.writeOverrides, {chain, states, targets, over});
    }
    context.invoke(callbacks.prepareLinks, {solver, p, targets});
    if (reset.truth()) {
        const auto fit = flag(context, p, "dynamicOnly") ? args[3] : callbacks.solveIslands;
        context.invoke(fit, {p, targets, over, reset});
        for (int n = 1; n <= count; ++n)
            context.set(context.rawGet(chains, n), "dynamicDirty", {});
    } else {
        context.invoke(callbacks.solveStrips, {p, targets, over, !flag(context, solver, "live")});
    }
    save(context, callbacks, p, true);
    return {reset.truth() || flag(context, solver, "live") ? over : context.get(solver, "direct")};
}

void remember(Context &context, Value particle) {
    const auto history = context.get(particle, "before");
    for (int i = 1; i <= 3; ++i)
        context.set(history, i, context.rawGet(particle, i));
}

Vec readRequest(Context &context, Value row) {
    return {context.get(row, "requestX").number(), context.get(row, "requestY").number(),
            context.get(row, "requestZ").number()};
}

void writeRequest(Context &context, Value row, Vec request) {
    context.set(row, "requestX", request.x);
    context.set(row, "requestY", request.y);
    context.set(row, "requestZ", request.z);
}

void seedDisplay(Context &context, const DirectCallbacks &callbacks, Value p, Value chain,
                 Value states, Value raw, Value over, Value targets, Value base, Value reset,
                 Value dt, bool tails) {
    context.set(states, "garmentFrames", targets);
    if (reset.truth())
        context.set(states, "pointList", {});
    const auto bias = tails ? context.invoke(callbacks.tailWeight, {p, states, chain, targets, dt, reset})[0].number()
                            : 0.;
    const auto joints = context.get(chain, "j");
    const auto count = static_cast<int>(context.length(states));
    Value parent;
    for (int j = 1; j <= count; ++j) {
        const auto particle = context.rawGet(states, j);
        remember(context, particle);
        const auto node = context.get(particle, "node");
        auto shown = context.rawGet(over, node);
        if (!shown.truth())
            shown = context.rawGet(raw, node);
        const auto request = point(context, shown);
        if (j > 1 && !reset.truth()) {
            const auto prior = point(context, particle) - readRequest(context, particle);
            auto current = request + Vec{prior.x / 3, prior.y / 3, prior.z / 3};
            const auto target = context.rawGet(targets, node);
            if (bias > 0) {
                double weight = bias * (j - 1);
                if (j == count)
                    weight *= .5;
                current = current + (point(context, target) - current) * weight;
            }
            setPoint(context, particle, current);
            Value animation = false;
            if (j < count)
                animation = base.truth() ? context.rawGet(base, j) : base;
            context.set(particle, "animation", animation);
            if (!animation.truth())
                context.invoke(callbacks.edgeFrame, {particle, context.rawGet(joints, j),
                                                      context.rawGet(targets, parent), target});
        } else {
            setPoint(context, particle, request);
        }
        writeRequest(context, particle, request);
        parent = node;
    }
    if (!reset.truth()) {
        context.invoke(callbacks.fitChain, {chain, states, 2});
        context.invoke(callbacks.resolvePoints, {chain, states, p, reset});
    }
}

Row directDisplay(Context &context, const DirectCallbacks &callbacks, const Row &args) {
    const auto solver = args[0], raw = args[1], over = args[2], reset = args[3], sameSample = args[4];
    const double dt = args[5].truth() ? args[5].number() : 1. / 60.;
    const auto p = profile(context, solver);
    auto fixed = sameSample.truth() ? profile(context, sameSample) : sameSample;
    const bool tails = flag(context, p, "tails");
    if (reset.truth()) {
        context.set(p, "tailClock", {});
    } else if (tails) {
        const auto clock = context.get(p, "tailClock");
        context.set(p, "tailClock", (clock.truth() ? clock.number() : 0.) + dt);
    }
    auto targets = fixed.truth() ? context.get(fixed, "targets") : Value{};
    if (!targets.truth())
        targets = sampleTargets(context, solver, raw, p);
    if (tryBorrow(context, callbacks, p, targets, over, reset))
        return {over};

    // Borrowing advances particles while the local edge frames remain untouched.
    if (sameSample.truth()) {
        const auto group = context.get(fixed, "directGroup");
        if (group.truth() && flag(context, group, "borrowed"))
            fixed = {};
    }
    context.invoke(callbacks.colliders, {p, raw, fixed});
    const auto order = context.get(p, "order"), chains = context.get(p, "chains");
    const auto fixedChains = fixed.truth() ? context.get(fixed, "chains") : fixed;
    for (int n = 1, count = static_cast<int>(context.length(chains)); n <= count; ++n) {
        const auto base = fixedChains.truth() ? context.rawGet(fixedChains, n) : fixedChains;
        seedDisplay(context, callbacks, p, context.rawGet(order, n), context.rawGet(chains, n),
                    raw, over, targets, base, reset, args[5], tails);
    }
    if (!reset.truth()) {
        context.invoke(callbacks.prepareLinks, {solver, p, targets, fixed});
        context.invoke(callbacks.solveStrips, {p, targets, over, false});
        if (tails)
            context.invoke(callbacks.recoverTails, {p, targets, over, dt});
    } else {
        context.invoke(callbacks.rememberDynamic, {p, over});
    }
    save(context, callbacks, p, false);
    return {over};
}

Row bindDirectHost(Context &context, const Row &args) {
    constexpr int callbackCount = 14;
    for (int i = 0; i < callbackCount; ++i) {
        if (!args[i].isFunction())
            throw std::invalid_argument("Invalid direct solver callback");
    }
    const DirectCallbacks callbacks{args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7],
                                    args[8], args[9], args[10], args[11], args[12], args[13]};
    const auto roots = context.cell(context.table(args));
    const auto step = context.function([callbacks](Context &ctx, const Row &call) {
        return directStep(ctx, callbacks, call);
    }, {roots});
    const auto display = context.function([callbacks](Context &ctx, const Row &call) {
        return directDisplay(ctx, callbacks, call);
    }, {roots});
    return {step, display};
}

struct ContactCallbacks {
    Value reserve, interpolate, write, tick, step, display, follow, localize, world;
};

struct ContactFrame {
    Context &context;
    const ContactCallbacks &callbacks;
    Value state, scope, pose, previous;
    double dt, fixed;

    Value interpolate(double fraction) const;
    void write(Value solved) const;
    void tick(Value solver, int step, bool intermediate) const;
    void live(Value solver) const;
    void solve() const;
};

Value ContactFrame::interpolate(double fraction) const {
    auto subA = context.get(state, "subA");
    if (!subA.truth()) {
        context.invoke(callbacks.reserve, {state, pose});
        subA = context.get(state, "subA");
    }
    const auto scratch = context.get(state, "lastFixed") == subA ? context.get(state, "subB") : subA;
    return context.invoke(callbacks.interpolate, {context.get(state, "poseGroups"), previous, pose, fraction, scratch})[0];
}

void ContactFrame::write(Value solved) const {
    context.invoke(callbacks.write, {state, pose, solved});
}

void ContactFrame::tick(Value solver, int step, bool intermediate) const {
    context.invoke(callbacks.tick, {solver, scope, step, intermediate});
}

void ContactFrame::live(Value solver) const {
    const auto clock = liveClock(context.get(state, "liveRemainder").number(), dt, fixed);
    const auto steps = static_cast<int>(clock.steps);
    context.set(state, "ticks", steps);
    context.set(state, "liveRemainder", clock.remainder);
    const auto ratio = clock.ratio == 0 ? Value{} : Value(clock.ratio);
    if (context.get(solver, "ratio") != ratio) {
        context.set(solver, "ratio", ratio);
        const auto chains = context.get(profile(context, solver), "chains");
        for (int n = 1, count = static_cast<int>(context.length(chains)); n <= count; ++n)
            context.set(context.rawGet(chains, n), "timeRatio", ratio);
    }
    const auto swing = context.get(solver, "swing");
    for (int i = 1; i <= steps; ++i) {
        const auto input = i == steps ? pose : interpolate(static_cast<double>(i) / steps);
        const auto solved = swing.truth()
            ? context.invoke(swing, {input, i == steps ? context.get(state, "sampledCols") : Value(false)})[0]
            : context.invoke(callbacks.step, {solver, input, false, false})[0];
        context.set(state, "lastFixed", input);
        if (i == steps) {
            context.set(state, "previous", pose);
            write(solved);
        }
    }
}

void ContactFrame::solve() const {
    const auto carry = context.get(state, "acc").number();
    const auto garment = context.get(state, "garment");
    const bool aligned = dt == fixed && carry == 0 && context.get(state, "lastFixed") == previous &&
        scope.truth() && flag(context, scope, "components") &&
        flag(context, context.get(state, "def"), "links") && garment.truth() &&
        flag(context, garment, "allStream");
    if (aligned && context.invoke(callbacks.follow, {state, pose, scope})[0].truth()) {
        write(context.get(state, "shown"));
        return;
    }
    const auto sim = context.get(state, "sim");
    if (sim.truth() && flag(context, sim, "live")) {
        live(sim);
        return;
    }

    const auto guarded = flag(context, context.get(state, "clockGuard"), "fixed");
    const auto clock = contactClock(carry, dt, fixed, guarded, flag(context, state, "nearTick"));
    const auto steps = static_cast<int>(clock.steps);
    context.set(state, "acc", clock.remainder);
    context.set(state, "nearTick", clock.nearTick);
    context.set(state, "ticks", steps);
    const auto simProfile = profile(context, sim), display = context.get(state, "display");
    const auto displayProfile = profile(context, display);
    context.set(displayProfile, "frameRounds", steps > 0 ? 1 : 2);
    for (int j = 1; j <= steps; ++j) {
        double fraction = (fixed * j - carry) / dt;
        if (!clock.borrowed)
            fraction = std::min(1., fraction);
        const auto input = fraction == 1 ? pose : interpolate(fraction);
        context.set(simProfile, "frameRounds", j == steps ? 1 : 2);
        tick(sim, j, j < steps || input != pose);
        const auto solved = context.invoke(callbacks.step, {sim, input, false, true, j < steps - 1})[0];
        if (j >= steps - 1) {
            const auto prior = context.get(state, "prior"), current = context.get(state, "current");
            const auto older = context.get(state, "older");
            context.set(state, "current", context.invoke(callbacks.localize, {state, input, solved, older})[0]);
            context.set(state, "older", prior);
            context.set(state, "prior", current);
        }
        context.set(state, "lastFixed", input);
    }
    context.set(state, "previous", pose);
    double phase = clock.remainder / fixed;
    const bool borrowed = phase < -1.e-7 && flag(context, state, "prior");
    if (borrowed)
        phase += 1;
    const auto prior = context.get(state, borrowed ? "older" : "prior");
    const auto current = context.get(state, borrowed ? "prior" : "current");
    const auto shown = context.invoke(callbacks.world, {state, pose, prior, current, phase})[0];
    tick(display, 10, false);
    const auto sameSample = context.get(state, "lastFixed") == pose ? sim : Value(false);
    write(context.invoke(callbacks.display, {display, pose, shown, false, sameSample, dt})[0]);

    if (aligned) {
        const auto fixedGroup = context.get(simProfile, "whole"), output = context.get(displayProfile, "whole");
        if (fixedGroup.truth() && output.truth() && flag(context, output, "outputMap") &&
            !flag(context, output, "borrowed") && !flag(context, fixedGroup, "borrowed")) {
            auto completed = context.get(scope, "completed");
            if (!completed.truth()) {
                completed = context.table();
                context.set(scope, "completed", completed);
            }
            context.set(completed, context.get(output, "signature"), state);
        }
    }
}

Row bindContactClock(Context &context, const Row &args) {
    const auto table = args[0];
    if (!table.isTable())
        throw std::invalid_argument("Invalid contact solver callbacks");
    const ContactCallbacks callbacks{
        context.get(table, "reserve"), context.get(table, "interpolate"), context.get(table, "write"),
        context.get(table, "tick"), context.get(table, "step"), context.get(table, "display"),
        context.get(table, "follow"), context.get(table, "localize"), context.get(table, "world")};
    const auto root = context.cell(table);
    return {context.function([callbacks](Context &ctx, const Row &call) {
        const ContactFrame frame{ctx, callbacks, call[0], call[2], call[3], call[4],
                                 call[1].number(), call[5].number()};
        frame.solve();
        return Row{};
    }, {root})};
}

} // namespace

void installDirectHosts(Context &context) {
    context.setGlobal("IASPalBindDirectHost", context.function(bindDirectHost));
    context.setGlobal("IASPalBindContactClock", context.function(bindContactClock));
}

} // namespace ias::game::secondary
