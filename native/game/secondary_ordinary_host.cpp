#include "secondary_ordinary_host.hpp"

#include "../solver.h"
#include "secondary_value.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace ias::game::secondary {
namespace {

using Tick = std::int64_t;

Value either(Value first, Value second) {
    return first.truth() ? first : second;
}

void callStep(Context &ctx, Value child, const Row &args) {
    ctx.invoke(ctx.get(child, "step"), {child, args[1], args[2]});
}

Row stepViews(Context &ctx, const Row &args) {
    const auto state = args[0];
    const auto inputs = ctx.get(state, "viewInputs");
    ctx.set(inputs, "capture", true);
    const auto supplied = ctx.get(state, "sampledInputs");
    const auto definition = ctx.get(state, "def");
    const auto sources = ctx.get(definition, "sources");
    const auto sourceCount = ctx.length(sources);
    for (std::size_t i = 1; i <= sourceCount; ++i) {
        const auto id = ctx.get(sources, i);
        ctx.set(inputs, id, supplied.truth() ? ctx.get(supplied, id) : supplied);
    }

    const auto bodies = ctx.get(state, "frameBodies");
    if (bodies.truth()) {
        const auto bodyCount = ctx.length(ctx.get(definition, "cols"));
        for (std::size_t i = 1; i <= bodyCount; ++i)
            ctx.set(bodies, i, {});
    }
    const auto views = ctx.get(state, "views");
    const auto viewCount = ctx.length(views);
    for (std::size_t i = 1; i <= viewCount; ++i) {
        const auto child = ctx.get(views, i);
        ctx.set(child, "sampledInputs", inputs);
        ctx.set(child, "sampledCols", ctx.get(state, "sampledCols"));
        callStep(ctx, child, args);
    }
    ctx.set(inputs, "capture", {});
    return {};
}

Row stepSplit(Context &ctx, const Row &args) {
    const auto ordinary = ctx.get(args[0], "ordinary");
    callStep(ctx, ordinary, args);
    const auto contact = ctx.get(args[0], "contact");
    const auto previous = ctx.get(ordinary, "previous");
    ctx.set(contact, "sampledInputs", either(ctx.get(ordinary, "viewInputs"), previous));

    auto bodies = ctx.get(ordinary, "frameBodies");
    if (!bodies.truth()) {
        if (!ctx.get(ordinary, "stripPlan").truth() && ctx.get(ordinary, "lastFixed") == previous) {
            const auto profiles = ctx.get(ctx.get(ordinary, "sim"), "profiles");
            bodies = ctx.get(ctx.get(profiles, 1), "cols");
        } else {
            bodies = false;
        }
    }
    ctx.set(contact, "sampledCols", bodies);
    callStep(ctx, contact, args);
    return {};
}

Vec point(Context &ctx, Value row) {
    return {ctx.get(row, 1).number(), ctx.get(row, 2).number(), ctx.get(row, 3).number()};
}

Quat orientation(Context &ctx, Value row, int first) {
    return {ctx.get(row, first).number(), ctx.get(row, first + 1).number(),
            ctx.get(row, first + 2).number(), ctx.get(row, first + 3).number()};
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

Value outputRow(Context &ctx, Value table, Value id) {
    const auto row = ctx.get(table, id);
    return row.truth() ? row : ctx.table();
}

void storePose(Context &ctx, Value row, const Pose &pose) {
    int index = 1;
    for (double value : {pose.p.x, pose.p.y, pose.p.z, pose.q.x, pose.q.y, pose.q.z, pose.q.w})
        ctx.set(row, index++, value);
}

Value makePose(Context &ctx, const Pose &pose) {
    return ctx.table({pose.p.x, pose.p.y, pose.p.z, pose.q.x, pose.q.y, pose.q.z, pose.q.w});
}

enum OrdinaryFunction {
    Sample,
    Localize,
    WritePose,
    ReserveSubsteps,
    Interpolate,
    AnchorLocal,
    AnchorWorld,
    Blend,
    OrdinarySolver,
    BindRelativeBranches,
    BindLocalSamples,
    FunctionCount
};

using Callbacks = std::array<Cell *, FunctionCount>;

class OrdinaryFrame {
  public:
    OrdinaryFrame(Context &context, const Row &args, const Callbacks &callbacks)
        : ctx(context), state(args[0]), scope(args[2]), callbacks(callbacks),
          definition(ctx.get(state, "def")), dt(args[1].number()),
          fixed(either(ctx.get(definition, "fixed_dt"), 1. / 60.).number()) {}

    void step();

  private:
    Context &ctx;
    Value state;
    Value scope;
    const Callbacks &callbacks;
    Value definition;
    double dt;
    double fixed;

    Value get(const char *key) const { return ctx.get(state, key); }
    void set(const char *key, Value value) { ctx.set(state, key, value); }
    bool has(const char *key) const { return get(key).truth(); }
    Value call(OrdinaryFunction op, const Row &args) { return ctx.invoke(callbacks[op]->value, args)[0]; }
    Value solve(const char *op, const Row &args) {
        return ctx.invoke(ctx.get(callbacks[OrdinarySolver]->value, op), args)[0];
    }

    void localize() { call(Localize, {state}); }
    void writePose(Value pose, Value result, Value parents = {}) { call(WritePose, {state, pose, result, parents}); }
    Value anchorLocal(Value pose, Value result, Value out, Value anchors = {}) {
        return call(AnchorLocal, {state, pose, result, out, anchors});
    }
    Value anchorWorld(Value pose, Value prior, Value result, double phase) {
        return call(AnchorWorld, {state, pose, prior, result, phase});
    }

    Value tickBucket(Tick tick);
    bool teleported(Value previous, Value pose) const;
    Value interpolated(Value previous, Value pose, double fraction);
    void recordTick(Value input, Value over, Value sim, double fraction);
    void ordinaryTicks(Value previous, Value pose, Tick steps, double carry);
    void restoreCompleteSample(Value pose);
    void buildDirectParents(Value over);
    void bindOrdinaryRoute(Value pose, Value profile, Value over, Value current);
    void reset(Value pose);
    Value blendStrip(Value prior, Value current, double phase);
    void render(Value pose, double phase);
};

Value OrdinaryFrame::tickBucket(Tick tick) {
    if (!scope.truth())
        return {};
    auto bucket = ctx.get(scope, tick);
    if (!bucket.truth()) {
        bucket = ctx.table();
        ctx.set(bucket, "scope", scope);
        ctx.set(scope, tick, bucket);
    }
    return bucket;
}

bool OrdinaryFrame::teleported(Value previous, Value pose) const {
    const auto roots = get("roots");
    const auto count = ctx.length(roots);
    for (std::size_t i = 1; i <= count; ++i) {
        const auto id = ctx.get(roots, i);
        if ((point(ctx, ctx.get(previous, id)) - point(ctx, ctx.get(pose, id))).squared() > 9.)
            return true;
    }
    return false;
}

Value OrdinaryFrame::interpolated(Value previous, Value pose, double fraction) {
    auto scratch = get("subA");
    if (!scratch.truth()) {
        call(ReserveSubsteps, {state, pose});
        scratch = get("subA");
    }
    if (scratch == get("lastFixed"))
        scratch = get("subB");
    return call(Interpolate, {get("poseGroups"), previous, pose, fraction, scratch});
}

void OrdinaryFrame::recordTick(Value input, Value over, Value sim, double fraction) {
    const auto current = get("current");
    const auto prior = get("prior");
    const auto currentInput = get("currentInput");
    const auto relative = has("relativeAnchors");
    if (has("directParents") || has("reverseAnchors")) {
        ctx.set(sim, "overrides", either(prior, get("spare")));
        set("prior", current);
        set("current", over);
        set("priorInput", currentInput);
        set("currentInput", input);
        if (fraction != 1.) {
            anchorLocal(input, over, over);
            set("currentInput", {});
        }
        return;
    }
    if (relative && fraction == 1.) {
        const auto out = anchorLocal(input, over, prior, get("worldAnchors"));
        const auto ids = get("relativeIDs");
        const auto count = ctx.length(ids);
        for (std::size_t i = 1; i <= count; ++i) {
            const auto id = ctx.get(ids, i);
            const auto previous = outputRow(ctx, out, id);
            ctx.set(out, id, ctx.get(over, id));
            ctx.set(over, id, previous);
        }
        set("prior", current);
        set("current", out);
        set("priorInput", currentInput);
        set("currentInput", input);
        return;
    }
    const auto out = anchorLocal(input, over, prior);
    set("prior", current);
    set("current", out);
    if (relative) {
        set("priorInput", currentInput);
        set("currentInput", {});
    }
}

void OrdinaryFrame::ordinaryTicks(Value previous, Value pose, Tick steps, double carry) {
    const auto sim = get("sim");
    const auto profile = ctx.get(ctx.get(sim, "profiles"), 1);
    const auto strip = get("stripPlan");
    const auto bodies = get("frameBodies");
    for (Tick i = 1; i <= steps; ++i) {
        const auto fraction = std::min(1., (fixed * i - carry) / dt);
        const auto input = fraction == 1. ? pose : interpolated(previous, pose, fraction);
        const bool store = i >= steps - 1;
        if (strip.truth()) {
            const auto output = store ? either(get("prior"), ctx.get(strip, "spare")) : Value{};
            solve("localStep", {profile, strip, input, output});
            if (output.truth()) {
                set("prior", get("current"));
                set("current", output);
            }
        } else {
            if (bodies.truth())
                ctx.set(profile, "frameBodies", input == pose ? bodies : Value{false});
            const auto over = solve("step", {sim, input, false, tickBucket(i), i < steps, i < steps - 1});
            if (store)
                recordTick(input, over, sim, fraction);
        }
        set("lastFixed", input);
    }
}

void OrdinaryFrame::restoreCompleteSample(Value pose) {
    const auto strip = get("stripPlan");
    auto groups = get("fullPoseGroups");
    if (!groups.truth() && !strip.truth())
        return;
    const auto sampled = ctx.table();
    const auto poseGroups = get("poseGroups");
    const auto sampledCount = ctx.length(poseGroups);
    for (std::size_t i = 1; i <= sampledCount; ++i) {
        const auto bones = ctx.get(ctx.get(poseGroups, i), "bones");
        const auto count = ctx.length(bones);
        for (std::size_t j = 1; j <= count; ++j)
            ctx.set(sampled, ctx.get(ctx.get(bones, j), 1), true);
    }
    if (!groups.truth())
        groups = ctx.get(strip, "fullGroups");
    set("poseGroups", groups);
    set("fullPoseGroups", {});
    set("stripPlan", {});
    set("localNodes", {});

    // Restore rigid descendants omitted by the local route, in authored order.
    const auto groupCount = ctx.length(groups);
    for (std::size_t i = 1; i <= groupCount; ++i) {
        const auto bones = ctx.get(ctx.get(groups, i), "bones");
        const auto count = ctx.length(bones);
        for (std::size_t j = 1; j <= count; ++j) {
            const auto bone = ctx.get(bones, j);
            const auto id = ctx.get(bone, 1);
            if (ctx.get(sampled, id).truth())
                continue;
            const auto parent = ctx.get(pose, ctx.get(bone, 2));
            const auto p = ctx.get(bone, 3);
            const auto q = ctx.get(bone, 4);
            const auto result = outputRow(ctx, pose, id);
            storePose(ctx, result, compose({point(ctx, parent), orientation(ctx, parent, 4)},
                                           {point(ctx, p), orientation(ctx, q, 1)}));
            ctx.set(result, "version", ctx.get(parent, "version"));
            ctx.set(pose, id, result);
        }
    }
}

void OrdinaryFrame::buildDirectParents(Value over) {
    const auto parents = ctx.table();
    const auto identity = makePose(ctx, {});
    const auto bones = ctx.get(definition, "localBones");
    const auto boneCount = ctx.length(bones);
    for (std::size_t i = 1; i <= boneCount; ++i) {
        const auto bone = ctx.get(bones, i);
        const auto id = ctx.get(bone, 1);
        const auto parent = ctx.get(bone, 2);
        if (ctx.get(over, id).truth() && !ctx.get(over, parent).truth()) {
            const auto inverse = orientation(ctx, ctx.get(bone, 4), 1).inverse();
            const auto offset = Vec{} - point(ctx, ctx.get(bone, 3));
            ctx.set(parents, id, makePose(ctx, compose({{}, inverse}, {offset, {}})));
        }
    }
    const auto chains = ctx.get(definition, "chains");
    const auto chainCount = ctx.length(chains);
    for (std::size_t i = 1; i <= chainCount; ++i) {
        const auto chain = ctx.get(chains, i);
        if (!ctx.get(chain, "root_swing").truth()) {
            const auto pin = ctx.get(ctx.get(chain, "j"), 2);
            ctx.set(parents, ctx.get(ctx.get(pin, 1), 1), identity);
        }
    }
    set("directParents", parents);
}

void OrdinaryFrame::bindOrdinaryRoute(Value pose, Value profile, Value over, Value current) {
    const auto strip = solve("beginLocal", {profile, pose, current});
    set("stripPlan", strip);
    if (strip.truth()) {
        ctx.set(strip, "fullGroups", get("poseGroups"));
        set("poseGroups", ctx.get(strip, "groups"));
    } else {
        const auto swing = solve("bindSwing", {profile});
        ctx.set(profile, "swingPlan", swing);
        if (!swing.truth())
            ctx.set(profile, "parts", solve("bindParts", {profile, pose, current}));
    }
    const auto parts = ctx.get(profile, "parts");
    const bool partitioned = parts.truth();
    if ((ctx.get(profile, "swingPlan").truth() || partitioned) && solve("directParents", {definition}).truth()) {
        buildDirectParents(over);
    } else if (partitioned && solve("directParents", {definition, true}).truth()) {
        const auto anchors = get("anchors");
        const auto count = ctx.length(anchors);
        const auto reverse = ctx.table();
        for (std::size_t i = 1; i <= count; ++i)
            ctx.set(reverse, i, ctx.get(anchors, count + 1 - i));
        set("reverseAnchors", reverse);
    } else if (partitioned && !has("relativeParents")) {
        set("relativeParents", call(BindRelativeBranches, {state}));
    }
    if (partitioned)
        call(BindLocalSamples, {state, parts});
}

void OrdinaryFrame::reset(Value pose) {
    set("ticks", 1);
    set("didReset", true);
    restoreCompleteSample(pose);

    const auto sim = solve("new", {ctx.table({definition})});
    set("sim", sim);
    set("acc", 0);
    const auto profile = ctx.get(ctx.get(sim, "profiles"), 1);
    ctx.set(profile, "frameBodies", get("frameBodies"));
    const auto over = solve("step", {sim, pose, true, tickBucket(0)});
    ctx.set(profile, "frameBodies", {});
    const auto current = anchorLocal(pose, over, get("current"));
    set("current", current);
    if (ctx.get(definition, "links").truth() || ctx.get(definition, "dynamic").truth())
        bindOrdinaryRoute(pose, profile, over, current);
    set("prior", {});
    set("priorInput", {});
    set("currentInput", {});
    if (has("directParents") || has("reverseAnchors")) {
        const auto spare = ctx.table();
        for (const auto &entry : ctx.pairs(over))
            ctx.set(spare, entry.first, ctx.table());
        set("spare", spare);
    }
}

Value OrdinaryFrame::blendStrip(Value prior, Value current, double phase) {
    const auto shown = get("shown");
    const auto bones = ctx.get(definition, "localBones");
    const auto count = ctx.length(bones);
    for (std::size_t i = 1; i <= count; ++i) {
        const auto id = ctx.get(ctx.get(bones, i), 1);
        const auto pose = ctx.get(current, id);
        if (pose.truth()) {
            const auto out = outputRow(ctx, shown, id);
            ctx.set(shown, id, call(Blend, {out, ctx.get(prior, id), pose, phase}));
        }
    }
    return shown;
}

void OrdinaryFrame::render(Value pose, double phase) {
    const auto prior = get("prior");
    const auto direct = get("directParents");
    const bool reverse = has("reverseAnchors");
    if (reverse || direct.truth()) {
        if (phase == 0. && prior.truth()) {
            const auto input = get("priorInput");
            if (reverse) {
                if (input.truth())
                    writePose(input, prior);
                else
                    writePose(pose, anchorWorld(pose, {}, prior, 0.));
            } else {
                if (input.truth())
                    writePose(input, prior, get("localNodes"));
                else
                    writePose(pose, prior, direct);
            }
            return;
        }
        localize();
    }

    const auto strip = get("stripPlan");
    const auto current = get("current");
    if (strip.truth() || direct.truth()) {
        auto out = current;
        if (prior.truth())
            out = phase == 0. ? prior : blendStrip(prior, current, phase);
        writePose(strip.truth() ? ctx.get(strip, "rest") : pose, out, direct);
        return;
    }

    auto parents = get("relativeParents");
    if (has("relativeAnchors")) {
        if (phase != 0.) {
            localize();
        } else {
            const auto input = get("priorInput");
            if (input.truth()) {
                parents = get("rawParents");
                for (const auto &[id, parent] : ctx.pairs(get("rootInputs")))
                    ctx.set(parents, id, ctx.get(input, parent));
            }
        }
    }
    writePose(pose, anchorWorld(pose, prior, current, phase), parents);
}

void OrdinaryFrame::step() {
    const auto carryValue = get("acc");
    auto carry = carryValue.isNumber() ? carryValue.number() : 0.;
    if ((has("directParents") || has("relativeAnchors") || has("reverseAnchors")) && carry + dt < fixed)
        localize();
    const auto pose = call(Sample, {state});
    if (ctx.length(ctx.get(definition, "chains")) == 0) {
        set("previous", pose);
        writePose(pose, get("shown"));
        return;
    }

    const auto previous = get("previous");
    double phase = 0.;
    if (!previous.truth() || dt > fixed * 8. + 1.e-7 || teleported(previous, pose)) {
        reset(pose);
    } else {
        carry = get("acc").number();
        const auto count = std::floor((carry + dt) / fixed + 1.e-7);
        constexpr double bound = 9223372036854775808.0;
        if (count < -bound || !(count < bound))
            throw std::runtime_error("IAS ordinary tick count is out of range");
        const auto steps = static_cast<Tick>(count);
        const auto remainder = std::max(0., carry + dt - count * fixed);
        set("acc", remainder);
        set("ticks", steps);
        if (steps > 0)
            ordinaryTicks(previous, pose, steps, carry);
        phase = remainder / fixed;
    }
    set("previous", pose);
    render(pose, phase);
}

Row bindOrdinary(Context &context, const Row &args) {
    Callbacks callbacks{};
    std::vector<Cell *> roots;
    roots.reserve(FunctionCount);
    for (std::size_t i = 0; i < FunctionCount; ++i) {
        if (i == OrdinarySolver ? !args[i].isTable() : !args[i].isFunction())
            throw std::invalid_argument("invalid IAS ordinary host callback");
        callbacks[i] = context.cell(args[i]);
        roots.push_back(callbacks[i]);
    }
    return {context.function([callbacks](Context &ctx, const Row &inputs) -> Row {
        OrdinaryFrame(ctx, inputs, callbacks).step();
        return {};
    }, std::move(roots))};
}

} // namespace

void installOrdinaryHost(Context &context) {
    const auto host = context.table();
    context.set(host, "views", context.function(stepViews));
    context.set(host, "split", context.function(stepSplit));
    context.set(host, "bindOrdinary", context.function(bindOrdinary));
    context.setGlobal("IASPalHostKernels", host);
}

} // namespace ias::game::secondary
