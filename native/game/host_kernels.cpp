#include "host_kernels.hpp"

#include <algorithm>
#include <cmath>
#include <memory>
#include <utility>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

constexpr auto hostType = "IASPal.HostFrame";

struct Write {
    Id id;
    Id parent;
    bool parentWritten;
};

struct HostState {
    HostFrame frame;
    std::vector<Write> bones;
    std::size_t leafCount;
};

enum Upvalue {
    Host = 1,
    Leaves,
    Root,
    Step,
    Input,
    Positions,
    Rotations,
    Written
};

HostState* getHost(lua_State* lua, int index) {
    return *static_cast<HostState**>(lua_touserdata(lua, index));
}

int destroyHost(lua_State* lua) {
    delete getHost(lua, 1);
    return 0;
}

double number(lua_State* lua, int row, int field) {
    lua_rawgeti(lua, row, field);
    const auto value = luaL_checknumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

Vec point(lua_State* lua, int row) {
    return {number(lua, row, 1), number(lua, row, 2), number(lua, row, 3)};
}

Quat orientation(lua_State* lua, int row, int first) {
    return {number(lua, row, first), number(lua, row, first + 1),
            number(lua, row, first + 2), number(lua, row, first + 3)};
}

Pose animated(lua_State* lua, Id id, const HostFrame::Input& input) {
    if (input.poses)
        return (*input.poses)[(*input.ids)[id]];
    lua_rawgeti(lua, lua_upvalueindex(Input), id);
    luaL_checktype(lua, -1, LUA_TTABLE);
    const int row = lua_gettop(lua);
    const Pose result{point(lua, row), orientation(lua, row, 4)};
    lua_pop(lua, 1);
    return result;
}

Pose compose(const Pose& parent, const Pose& local) {
    const auto [i, j, k, w] = parent.q;
    const auto [x, y, z] = local.p;
    const auto [a, b, c] = Vec{i, j, k}.cross(local.p) * 2;
    return {{parent.p.x + x + w * a + j * c - k * b,
             parent.p.y + y + w * b + k * a - i * c,
             parent.p.z + z + w * c + i * b - j * a},
            parent.q * local.q};
}

int get(lua_State* lua, int table, const char* field) {
    lua_getfield(lua, table, field);
    return lua_gettop(lua);
}

int get(lua_State* lua, int table, lua_Integer index) {
    lua_rawgeti(lua, table, index);
    return lua_gettop(lua);
}

int truth(lua_State* lua, int index) {
    return lua_toboolean(lua, index);
}

void put(lua_State* lua, int table, const char* field, int value) {
    lua_pushvalue(lua, value);
    lua_setfield(lua, table, field);
}

void put(lua_State* lua, int table, lua_Integer index, int value) {
    lua_pushvalue(lua, value);
    lua_rawseti(lua, table, index);
}

void clear(lua_State* lua, int table, const char* field) {
    lua_pushnil(lua);
    lua_setfield(lua, table, field);
}

void setNumber(lua_State* lua, int table, const char* field, double value) {
    lua_pushnumber(lua, value);
    lua_setfield(lua, table, field);
}

void setInteger(lua_State* lua, int table, const char* field, lua_Integer value) {
    lua_pushinteger(lua, value);
    lua_setfield(lua, table, field);
}

void callStep(lua_State* lua, int state) {
    lua_getfield(lua, state, "step");
    lua_pushvalue(lua, state);
    lua_pushvalue(lua, 2);
    lua_pushvalue(lua, 3);
    lua_call(lua, 3, 0);
}

int stepViews(lua_State* lua) {
    lua_settop(lua, 3);
    const int inputs = get(lua, 1, "viewInputs");
    lua_pushboolean(lua, true);
    lua_setfield(lua, inputs, "capture");
    const int supplied = get(lua, 1, "sampledInputs");
    const int definition = get(lua, 1, "def");
    const int sources = get(lua, definition, "sources");
    const auto sourceCount = lua_rawlen(lua, sources);
    for (std::size_t i = 1; i <= sourceCount; ++i) {
        const auto node = lua_tointeger(lua, get(lua, sources, i));
        lua_pop(lua, 1);
        if (truth(lua, supplied)) get(lua, supplied, node);
        else lua_pushvalue(lua, supplied);
        lua_rawseti(lua, inputs, node);
    }
    const int bodies = get(lua, 1, "frameBodies");
    if (truth(lua, bodies)) {
        const auto bodyCount = lua_rawlen(lua, get(lua, definition, "cols"));
        lua_pop(lua, 1);
        for (std::size_t i = 1; i <= bodyCount; ++i) {
            lua_pushnil(lua);
            lua_rawseti(lua, bodies, i);
        }
    }
    const int views = get(lua, 1, "views");
    const auto viewCount = lua_rawlen(lua, views);
    for (std::size_t i = 1; i <= viewCount; ++i) {
        const int child = get(lua, views, i);
        put(lua, child, "sampledInputs", inputs);
        lua_getfield(lua, 1, "sampledCols");
        lua_setfield(lua, child, "sampledCols");
        callStep(lua, child);
        lua_pop(lua, 1);
    }
    clear(lua, inputs, "capture");
    return 0;
}

int stepSplit(lua_State* lua) {
    lua_settop(lua, 3);
    const int ordinary = get(lua, 1, "ordinary");
    callStep(lua, ordinary);
    const int contact = get(lua, 1, "contact");
    const int inputs = get(lua, ordinary, "viewInputs");
    if (!truth(lua, inputs)) {
        lua_pop(lua, 1);
        lua_getfield(lua, ordinary, "previous");
    }
    lua_setfield(lua, contact, "sampledInputs");

    const int bodies = get(lua, ordinary, "frameBodies");
    if (truth(lua, bodies)) {
        lua_setfield(lua, contact, "sampledCols");
    } else {
        const int strip = get(lua, ordinary, "stripPlan");
        bool aligned = false;
        if (!truth(lua, strip)) {
            const int last = get(lua, ordinary, "lastFixed");
            const int previous = get(lua, ordinary, "previous");
            aligned = lua_rawequal(lua, last, previous);
        }
        if (aligned) {
            const int sim = get(lua, ordinary, "sim");
            const int profiles = get(lua, sim, "profiles");
            const int profile = get(lua, profiles, lua_Integer{1});
            lua_getfield(lua, profile, "cols");
        } else {
            lua_pushboolean(lua, false);
        }
        lua_setfield(lua, contact, "sampledCols");
    }
    callStep(lua, contact);
    return 0;
}

enum OrdinaryFunction {
    Sample = 1,
    Localize,
    WritePose,
    ReserveSubsteps,
    Interpolate,
    AnchorLocal,
    AnchorWorld,
    Blend,
    OrdinarySolver,
    BindRelativeBranches,
    BindLocalSamples
};

int retained(lua_State* lua, int function) {
    lua_pushvalue(lua, lua_upvalueindex(function));
    return lua_gettop(lua);
}

bool flag(lua_State* lua, int table, const char* field) {
    const bool result = truth(lua, get(lua, table, field));
    lua_pop(lua, 1);
    return result;
}

int fieldOr(lua_State* lua, int table, const char* field, int alternative) {
    int value = get(lua, table, field);
    if (!truth(lua, value)) {
        lua_pop(lua, 1);
        lua_pushvalue(lua, alternative);
    }
    return value;
}

int outputRow(lua_State* lua, int table, lua_Integer id) {
    const int row = get(lua, table, id);
    if (!truth(lua, row)) {
        lua_pop(lua, 1);
        lua_createtable(lua, 7, 0);
    }
    return row;
}

void storePose(lua_State* lua, int row, const Pose& pose) {
    int index = 1;
    for (double value : {pose.p.x, pose.p.y, pose.p.z, pose.q.x, pose.q.y, pose.q.z, pose.q.w}) {
        lua_pushnumber(lua, value);
        lua_rawseti(lua, row, index++);
    }
}

void localize(lua_State* lua) {
    retained(lua, Localize);
    lua_pushvalue(lua, 1);
    lua_call(lua, 1, 0);
}

void writePose(lua_State* lua, int pose, int result, int parents = 0) {
    retained(lua, WritePose);
    lua_pushvalue(lua, 1);
    lua_pushvalue(lua, pose);
    lua_pushvalue(lua, result);
    if (parents) lua_pushvalue(lua, parents);
    else lua_pushnil(lua);
    lua_call(lua, 4, 0);
}

int anchorLocal(lua_State* lua, int pose, int result, int out, int anchors = 0) {
    const int resultSlot = retained(lua, AnchorLocal);
    lua_pushvalue(lua, 1);
    lua_pushvalue(lua, pose);
    lua_pushvalue(lua, result);
    lua_pushvalue(lua, out);
    if (anchors) lua_pushvalue(lua, anchors);
    else lua_pushnil(lua);
    lua_call(lua, 5, 1);
    return resultSlot;
}

int anchorWorld(lua_State* lua, int pose, int prior, int result, double phase) {
    const int resultSlot = retained(lua, AnchorWorld);
    lua_pushvalue(lua, 1);
    lua_pushvalue(lua, pose);
    if (prior) lua_pushvalue(lua, prior);
    else lua_pushnil(lua);
    lua_pushvalue(lua, result);
    lua_pushnumber(lua, phase);
    lua_call(lua, 5, 1);
    return resultSlot;
}

int callFunction(lua_State* lua, int owner, const char* name, int first, int second = 0, int third = 0) {
    const int result = get(lua, owner, name);
    lua_pushvalue(lua, first);
    if (second) lua_pushvalue(lua, second);
    if (third) lua_pushvalue(lua, third);
    lua_call(lua, third ? 3 : second ? 2 : 1, 1);
    return result;
}

void tickBucket(lua_State* lua, lua_Integer tick) {
    if (!truth(lua, 3)) {
        lua_pushnil(lua);
        return;
    }
    const int bucket = get(lua, 3, tick);
    if (!truth(lua, bucket)) {
        lua_pop(lua, 1);
        lua_createtable(lua, 0, 1);
        put(lua, bucket, "scope", 3);
        put(lua, 3, tick, bucket);
    }
}

bool teleported(lua_State* lua, int previous, int pose) {
    const int roots = get(lua, 1, "roots");
    const auto n = lua_rawlen(lua, roots);
    for (std::size_t i = 1; i <= n; ++i) {
        const auto id = lua_tointeger(lua, get(lua, roots, i));
        lua_pop(lua, 1);
        const int a = get(lua, previous, id);
        const int b = get(lua, pose, id);
        const auto delta = point(lua, a) - point(lua, b);
        lua_pop(lua, 2);
        if (delta.squared() > 9) {
            lua_pop(lua, 1);
            return true;
        }
    }
    lua_pop(lua, 1);
    return false;
}

int interpolated(lua_State* lua, int previous, int pose, double fraction) {
    const int scratch = get(lua, 1, "subA");
    if (!truth(lua, scratch)) {
        retained(lua, ReserveSubsteps);
        lua_pushvalue(lua, 1);
        lua_pushvalue(lua, pose);
        lua_call(lua, 2, 0);
        lua_getfield(lua, 1, "subA");
        lua_replace(lua, scratch);
    }
    const int last = get(lua, 1, "lastFixed");
    if (lua_rawequal(lua, scratch, last)) {
        lua_pop(lua, 1);
        lua_getfield(lua, 1, "subB");
        lua_replace(lua, scratch);
    } else {
        lua_pop(lua, 1);
    }
    const int result = retained(lua, Interpolate);
    lua_getfield(lua, 1, "poseGroups");
    lua_pushvalue(lua, previous);
    lua_pushvalue(lua, pose);
    lua_pushnumber(lua, fraction);
    lua_pushvalue(lua, scratch);
    lua_call(lua, 5, 1);
    return result;
}

void replaceRelativeRows(lua_State* lua, int out, int over) {
    const int ids = get(lua, 1, "relativeIDs");
    const auto count = lua_rawlen(lua, ids);
    for (std::size_t i = 1; i <= count; ++i) {
        const auto id = lua_tointeger(lua, get(lua, ids, i));
        lua_pop(lua, 1);
        const int previous = outputRow(lua, out, id);
        const int current = get(lua, over, id);
        put(lua, out, id, current);
        put(lua, over, id, previous);
        lua_pop(lua, 2);
    }
    lua_pop(lua, 1);
}

void recordTick(lua_State* lua, int input, int over, int sim, double fraction) {
    const int current = get(lua, 1, "current");
    const int prior = get(lua, 1, "prior");
    const int currentInput = get(lua, 1, "currentInput");
    const bool relative = flag(lua, 1, "relativeAnchors");
    if (flag(lua, 1, "directParents") || flag(lua, 1, "reverseAnchors")) {
        put(lua, sim, "overrides", truth(lua, prior) ? prior : get(lua, 1, "spare"));
        put(lua, 1, "prior", current);
        put(lua, 1, "current", over);
        put(lua, 1, "priorInput", currentInput);
        put(lua, 1, "currentInput", input);
        if (fraction != 1) {
            anchorLocal(lua, input, over, over);
            clear(lua, 1, "currentInput");
        }
    } else if (relative && fraction == 1) {
        const int worldAnchors = get(lua, 1, "worldAnchors");
        const int out = anchorLocal(lua, input, over, prior, worldAnchors);
        replaceRelativeRows(lua, out, over);
        put(lua, 1, "prior", current);
        put(lua, 1, "current", out);
        put(lua, 1, "priorInput", currentInput);
        put(lua, 1, "currentInput", input);
    } else {
        const int out = anchorLocal(lua, input, over, prior);
        put(lua, 1, "prior", current);
        put(lua, 1, "current", out);
        if (relative) {
            put(lua, 1, "priorInput", currentInput);
            clear(lua, 1, "currentInput");
        }
    }
}

void ordinaryTicks(lua_State* lua, int previous, int pose, lua_Integer steps,
                   double carry, double fixed, double dt) {
    const int solver = lua_upvalueindex(OrdinarySolver);
    const int sim = get(lua, 1, "sim");
    const int profiles = get(lua, sim, "profiles");
    const int profile = get(lua, profiles, lua_Integer{1});
    const int strip = get(lua, 1, "stripPlan");
    const int bodies = get(lua, 1, "frameBodies");
    const int top = lua_gettop(lua);
    for (lua_Integer j = 1; j <= steps; ++j) {
        const double fraction = std::min(1., (fixed * j - carry) / dt);
        const int input = fraction == 1 ? pose : interpolated(lua, previous, pose, fraction);
        const bool store = j >= steps - 1;
        if (truth(lua, strip)) {
            const int spare = get(lua, strip, "spare");
            const int output = store ? fieldOr(lua, 1, "prior", spare) : 0;
            get(lua, solver, "localStep");
            lua_pushvalue(lua, profile);
            lua_pushvalue(lua, strip);
            lua_pushvalue(lua, input);
            if (output) lua_pushvalue(lua, output);
            else lua_pushnil(lua);
            lua_call(lua, 4, 0);
            if (output && truth(lua, output)) {
                lua_getfield(lua, 1, "current");
                lua_setfield(lua, 1, "prior");
                put(lua, 1, "current", output);
            }
        } else {
            if (truth(lua, bodies)) {
                if (lua_rawequal(lua, input, pose)) lua_pushvalue(lua, bodies);
                else lua_pushboolean(lua, false);
                lua_setfield(lua, profile, "frameBodies");
            }
            const int over = get(lua, solver, "step");
            lua_pushvalue(lua, sim);
            lua_pushvalue(lua, input);
            lua_pushboolean(lua, false);
            tickBucket(lua, j);
            lua_pushboolean(lua, j < steps);
            lua_pushboolean(lua, j < steps - 1);
            lua_call(lua, 6, 1);
            if (store) recordTick(lua, input, over, sim, fraction);
        }
        put(lua, 1, "lastFixed", input);
        lua_settop(lua, top);
    }
}

void collectGroupBones(lua_State* lua, int groups, int seen) {
    const auto count = lua_rawlen(lua, groups);
    for (std::size_t i = 1; i <= count; ++i) {
        const int group = get(lua, groups, i);
        const int bones = get(lua, group, "bones");
        const auto size = lua_rawlen(lua, bones);
        for (std::size_t j = 1; j <= size; ++j) {
            const int bone = get(lua, bones, j);
            const auto id = lua_tointeger(lua, get(lua, bone, lua_Integer{1}));
            lua_pop(lua, 2);
            lua_pushboolean(lua, true);
            lua_rawseti(lua, seen, id);
        }
        lua_pop(lua, 2);
    }
}

// Restore rigid descendants that the optimized local solver omitted from
// the current sample. The hierarchy is traversed in its authored order.
void restoreSample(lua_State* lua, int pose, int groups, int seen) {
    const auto count = lua_rawlen(lua, groups);
    for (std::size_t i = 1; i <= count; ++i) {
        const int group = get(lua, groups, i);
        const int bones = get(lua, group, "bones");
        const auto size = lua_rawlen(lua, bones);
        for (std::size_t j = 1; j <= size; ++j) {
            const int bone = get(lua, bones, j);
            const auto id = lua_tointeger(lua, get(lua, bone, lua_Integer{1}));
            lua_pop(lua, 1);
            const bool sampled = truth(lua, get(lua, seen, id));
            lua_pop(lua, 1);
            if (!sampled) {
                const auto parentId = lua_tointeger(lua, get(lua, bone, lua_Integer{2}));
                lua_pop(lua, 1);
                const int parent = get(lua, pose, parentId);
                const int p = get(lua, bone, lua_Integer{3});
                const int q = get(lua, bone, lua_Integer{4});
                const Pose row = compose({point(lua, parent), orientation(lua, parent, 4)},
                                         {point(lua, p), orientation(lua, q, 1)});
                const int out = outputRow(lua, pose, id);
                storePose(lua, out, row);
                lua_getfield(lua, parent, "version");
                lua_setfield(lua, out, "version");
                put(lua, pose, id, out);
                lua_pop(lua, 4);
            }
            lua_pop(lua, 1);
        }
        lua_pop(lua, 2);
    }
}

void restoreCompleteSample(lua_State* lua, int pose) {
    const int top = lua_gettop(lua);
    const int strip = get(lua, 1, "stripPlan");
    int groups = get(lua, 1, "fullPoseGroups");
    if (truth(lua, groups) || truth(lua, strip)) {
        lua_newtable(lua);
        const int seen = lua_gettop(lua);
        collectGroupBones(lua, get(lua, 1, "poseGroups"), seen);
        lua_pop(lua, 1);
        if (!truth(lua, groups)) groups = get(lua, strip, "fullGroups");
        put(lua, 1, "poseGroups", groups);
        clear(lua, 1, "fullPoseGroups");
        clear(lua, 1, "stripPlan");
        clear(lua, 1, "localNodes");
        restoreSample(lua, pose, groups, seen);
    }
    lua_settop(lua, top);
}

int pushPose(lua_State* lua, const Pose& pose) {
    lua_createtable(lua, 7, 0);
    const int row = lua_gettop(lua);
    storePose(lua, row, pose);
    return row;
}

void buildDirectParents(lua_State* lua, int definition, int over) {
    lua_newtable(lua);
    const int parents = lua_gettop(lua);
    const int identity = pushPose(lua, {});
    const int bones = get(lua, definition, "localBones");
    const auto boneCount = lua_rawlen(lua, bones);
    for (std::size_t i = 1; i <= boneCount; ++i) {
        const int bone = get(lua, bones, i);
        const auto id = lua_tointeger(lua, get(lua, bone, lua_Integer{1}));
        const auto parent = lua_tointeger(lua, get(lua, bone, lua_Integer{2}));
        const int current = get(lua, over, id);
        const int parentOver = get(lua, over, parent);
        if (truth(lua, current) && !truth(lua, parentOver)) {
            const int p = get(lua, bone, lua_Integer{3});
            const int q = get(lua, bone, lua_Integer{4});
            const auto inverse = orientation(lua, q, 1).inverse();
            const Vec v = Vec{} - point(lua, p);
            pushPose(lua, compose({{}, inverse}, {v, {}}));
            lua_rawseti(lua, parents, id);
        }
        lua_settop(lua, bones);
    }
    const int chains = get(lua, definition, "chains");
    const auto chainCount = lua_rawlen(lua, chains);
    for (std::size_t i = 1; i <= chainCount; ++i) {
        const int chain = get(lua, chains, i);
        if (!flag(lua, chain, "root_swing")) {
            const int joints = get(lua, chain, "j");
            const int joint = get(lua, joints, lua_Integer{2});
            const int nodes = get(lua, joint, lua_Integer{1});
            const auto id = lua_tointeger(lua, get(lua, nodes, lua_Integer{1}));
            put(lua, parents, id, identity);
        }
        lua_settop(lua, chains);
    }
    put(lua, 1, "directParents", parents);
}

bool directParents(lua_State* lua, int definition, bool reverse) {
    get(lua, lua_upvalueindex(OrdinarySolver), "directParents");
    lua_pushvalue(lua, definition);
    if (reverse) lua_pushboolean(lua, true);
    lua_call(lua, reverse ? 2 : 1, 1);
    const bool result = truth(lua, -1);
    lua_pop(lua, 1);
    return result;
}

void bindReverseAnchors(lua_State* lua) {
    lua_newtable(lua);
    const int reverse = lua_gettop(lua);
    const int anchors = get(lua, 1, "anchors");
    const auto count = lua_rawlen(lua, anchors);
    for (std::size_t i = 1; i <= count; ++i) {
        get(lua, anchors, count + 1 - i);
        lua_rawseti(lua, reverse, i);
    }
    put(lua, 1, "reverseAnchors", reverse);
}

void bindOrdinaryRoute(lua_State* lua, int definition, int pose, int profile, int over, int current) {
    const int solver = lua_upvalueindex(OrdinarySolver);
    const int strip = callFunction(lua, solver, "beginLocal", profile, pose, current);
    put(lua, 1, "stripPlan", strip);
    if (truth(lua, strip)) {
        lua_getfield(lua, 1, "poseGroups");
        lua_setfield(lua, strip, "fullGroups");
        lua_getfield(lua, strip, "groups");
        lua_setfield(lua, 1, "poseGroups");
    } else {
        const int swing = callFunction(lua, solver, "bindSwing", profile);
        put(lua, profile, "swingPlan", swing);
        if (!truth(lua, swing))
            put(lua, profile, "parts", callFunction(lua, solver, "bindParts", profile, pose, current));
    }
    const int parts = get(lua, profile, "parts");
    const bool partitioned = truth(lua, parts);
    if ((flag(lua, profile, "swingPlan") || partitioned) && directParents(lua, definition, false)) {
        buildDirectParents(lua, definition, over);
    } else if (partitioned && directParents(lua, definition, true)) {
        bindReverseAnchors(lua);
    } else if (partitioned && !flag(lua, 1, "relativeParents")) {
        retained(lua, BindRelativeBranches);
        lua_pushvalue(lua, 1);
        lua_call(lua, 1, 1);
        lua_setfield(lua, 1, "relativeParents");
    }
    if (partitioned) {
        retained(lua, BindLocalSamples);
        lua_pushvalue(lua, 1);
        lua_pushvalue(lua, parts);
        lua_call(lua, 2, 0);
    }
}

void resetOrdinary(lua_State* lua, int definition, int pose) {
    const int top = lua_gettop(lua);
    const int solver = lua_upvalueindex(OrdinarySolver);
    setInteger(lua, 1, "ticks", 1);
    lua_pushboolean(lua, true);
    lua_setfield(lua, 1, "didReset");
    restoreCompleteSample(lua, pose);
    const int sim = get(lua, solver, "new");
    lua_createtable(lua, 1, 0);
    put(lua, lua_gettop(lua), lua_Integer{1}, definition);
    lua_call(lua, 1, 1);
    put(lua, 1, "sim", sim);
    setInteger(lua, 1, "acc", 0);
    const int profiles = get(lua, sim, "profiles");
    const int profile = get(lua, profiles, lua_Integer{1});
    lua_getfield(lua, 1, "frameBodies");
    lua_setfield(lua, profile, "frameBodies");
    const int over = get(lua, solver, "step");
    lua_pushvalue(lua, sim);
    lua_pushvalue(lua, pose);
    lua_pushboolean(lua, true);
    tickBucket(lua, 0);
    lua_call(lua, 4, 1);
    clear(lua, profile, "frameBodies");
    const int current = anchorLocal(lua, pose, over, get(lua, 1, "current"));
    put(lua, 1, "current", current);
    if (flag(lua, definition, "links") || flag(lua, definition, "dynamic"))
        bindOrdinaryRoute(lua, definition, pose, profile, over, current);
    clear(lua, 1, "prior");
    clear(lua, 1, "priorInput");
    clear(lua, 1, "currentInput");
    if (flag(lua, 1, "directParents") || flag(lua, 1, "reverseAnchors")) {
        lua_newtable(lua);
        const int spare = lua_gettop(lua);
        lua_pushnil(lua);
        while (lua_next(lua, over)) {
            lua_pop(lua, 1);
            lua_pushvalue(lua, -1);
            lua_newtable(lua);
            lua_rawset(lua, spare);
        }
        put(lua, 1, "spare", spare);
    }
    lua_settop(lua, top);
}

int blendStrip(lua_State* lua, int definition, int prior, int current, double phase) {
    const int shown = get(lua, 1, "shown");
    const int bones = get(lua, definition, "localBones");
    const auto count = lua_rawlen(lua, bones);
    for (std::size_t i = 1; i <= count; ++i) {
        const int bone = get(lua, bones, i);
        const auto id = lua_tointeger(lua, get(lua, bone, lua_Integer{1}));
        lua_pop(lua, 2);
        const int pose = get(lua, current, id);
        if (truth(lua, pose)) {
            retained(lua, Blend);
            outputRow(lua, shown, id);
            get(lua, prior, id);
            lua_pushvalue(lua, pose);
            lua_pushnumber(lua, phase);
            lua_call(lua, 4, 1);
            lua_rawseti(lua, shown, id);
        }
        lua_pop(lua, 1);
    }
    return shown;
}

void renderOrdinary(lua_State* lua, int definition, int pose, double phase) {
    const int prior = get(lua, 1, "prior");
    const int direct = get(lua, 1, "directParents");
    const bool reverse = flag(lua, 1, "reverseAnchors");
    if (reverse || truth(lua, direct)) {
        if (phase == 0 && truth(lua, prior)) {
            const int input = get(lua, 1, "priorInput");
            if (reverse) {
                if (truth(lua, input)) writePose(lua, input, prior);
                else writePose(lua, pose, anchorWorld(lua, pose, 0, prior, 0.));
            } else {
                if (truth(lua, input)) writePose(lua, input, prior, get(lua, 1, "localNodes"));
                else writePose(lua, pose, prior, direct);
            }
            return;
        }
        localize(lua);
    }
    const int strip = get(lua, 1, "stripPlan");
    const int current = get(lua, 1, "current");
    if (truth(lua, strip) || truth(lua, direct)) {
        const int out = !truth(lua, prior) ? current :
            phase == 0 ? prior : blendStrip(lua, definition, prior, current, phase);
        const int frame = truth(lua, strip) ? get(lua, strip, "rest") : pose;
        writePose(lua, frame, out, direct);
        return;
    }

    int parents = get(lua, 1, "relativeParents");
    if (flag(lua, 1, "relativeAnchors")) {
        if (phase != 0) {
            localize(lua);
        } else {
            const int priorInput = get(lua, 1, "priorInput");
            if (truth(lua, priorInput)) {
                parents = get(lua, 1, "rawParents");
                const int roots = get(lua, 1, "rootInputs");
                lua_pushnil(lua);
                while (lua_next(lua, roots)) {
                    const auto parent = lua_tointeger(lua, -1);
                    lua_pop(lua, 1);
                    lua_pushvalue(lua, -1);
                    get(lua, priorInput, parent);
                    lua_rawset(lua, parents);
                }
            }
        }
    }
    writePose(lua, pose, anchorWorld(lua, pose, prior, current, phase), parents);
}

int stepOrdinary(lua_State* lua) {
    lua_settop(lua, 3);
    // A native outer step retains more Lua temporaries than a Lua call frame.
    luaL_checkstack(lua, 64, "IAS ordinary tick");
    const double dt = luaL_checknumber(lua, 2);
    const int definition = get(lua, 1, "def");
    const int fixedValue = get(lua, definition, "fixed_dt");
    const double fixed = truth(lua, fixedValue) ? luaL_checknumber(lua, fixedValue) : 1. / 60.;
    double carry = lua_tonumber(lua, get(lua, 1, "acc"));
    lua_pop(lua, 2);
    if ((flag(lua, 1, "directParents") || flag(lua, 1, "relativeAnchors") ||
         flag(lua, 1, "reverseAnchors")) && carry + dt < fixed)
        localize(lua);
    const int pose = retained(lua, Sample);
    lua_pushvalue(lua, 1);
    lua_call(lua, 1, 1);
    const int chains = get(lua, definition, "chains");
    if (lua_rawlen(lua, chains) == 0) {
        put(lua, 1, "previous", pose);
        writePose(lua, pose, get(lua, 1, "shown"));
        return 0;
    }
    const int previous = get(lua, 1, "previous");
    double phase = 0.;
    if (!truth(lua, previous) || dt > fixed * 8 + 1.e-7 || teleported(lua, previous, pose)) {
        resetOrdinary(lua, definition, pose);
    } else {
        carry = luaL_checknumber(lua, get(lua, 1, "acc"));
        lua_pop(lua, 1);
        const double count = std::floor((carry + dt) / fixed + 1.e-7);
        lua_Integer steps;
        if (!lua_numbertointeger(count, &steps))
            return luaL_error(lua, "IAS ordinary tick count is out of range");
        const double remainder = std::max(0., carry + dt - count * fixed);
        setNumber(lua, 1, "acc", remainder);
        setInteger(lua, 1, "ticks", steps);
        if (steps > 0) {
            const int top = lua_gettop(lua);
            ordinaryTicks(lua, previous, pose, steps, carry, fixed, dt);
            lua_settop(lua, top);
        }
        phase = remainder / fixed;
    }
    put(lua, 1, "previous", pose);
    renderOrdinary(lua, definition, pose, phase);
    return 0;
}

int bindOrdinary(lua_State* lua) {
    lua_settop(lua, BindLocalSamples);
    for (int i = 1; i <= BindLocalSamples; ++i)
        luaL_checktype(lua, i, i == OrdinarySolver ? LUA_TTABLE : LUA_TFUNCTION);
    lua_pushcclosure(lua, stepOrdinary, BindLocalSamples);
    return 1;
}

Pose localPose(lua_State* lua, const Write& bone, const HostFrame::Input& input) {
    lua_rawgeti(lua, lua_upvalueindex(Positions), bone.id);
    if (lua_toboolean(lua, -1)) {
        luaL_checktype(lua, -1, LUA_TTABLE);
        const Vec p = point(lua, lua_gettop(lua));
        lua_rawgeti(lua, lua_upvalueindex(Rotations), bone.id);
        luaL_checktype(lua, -1, LUA_TTABLE);
        const Quat q = orientation(lua, lua_gettop(lua), 1);
        lua_pop(lua, 2);
        return {p, q};
    }

    lua_pop(lua, 1);
    // Passive intermediaries inherit their simulated parent using today's
    // animation, even if they already have a pose in the output buffer.
    const auto source = animated(lua, bone.id, input);
    const auto parent = animated(lua, bone.parent, input);
    const auto inverse = parent.q.inverse();
    return {inverse.rotate(source.p - parent.p), inverse * source.q};
}

void mirrorPose(lua_State* lua, Id id, const Pose& pose) {
    const int table = lua_upvalueindex(Written);
    lua_rawgeti(lua, table, id);
    if (lua_isnil(lua, -1)) {
        lua_pop(lua, 1);
        lua_createtable(lua, 7, 0);
        lua_pushvalue(lua, -1);
        lua_rawseti(lua, table, id);
    }
    storePose(lua, lua_gettop(lua), pose);
    lua_pop(lua, 1);
}

int advance(lua_State* lua) {
    lua_settop(lua, 3);
    auto& host = *getHost(lua, lua_upvalueindex(Host));
    const auto input = host.frame.takeInput();
    lua_getfield(lua, 1, "previous");
    const bool previous = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    for (std::size_t i = 1; i <= host.leafCount; ++i) {
        lua_rawgeti(lua, lua_upvalueindex(Leaves), i);
        if (!previous) {
            lua_pushnil(lua);
            lua_setfield(lua, -2, "previous");
        }
        lua_pushinteger(lua, 0);
        lua_setfield(lua, -2, "ticks");
        lua_pushboolean(lua, false);
        lua_setfield(lua, -2, "didReset");
        lua_pop(lua, 1);
    }

    lua_pushvalue(lua, lua_upvalueindex(Step));
    lua_pushvalue(lua, lua_upvalueindex(Root));
    lua_pushvalue(lua, 2);
    lua_pushvalue(lua, 3);
    lua_call(lua, 3, 0);

    int ticks = 0;
    bool reset = false;
    lua_getfield(lua, 1, "display");
    bool displayed = lua_toboolean(lua, -1);
    for (std::size_t i = 1; i <= host.leafCount; ++i) {
        lua_rawgeti(lua, lua_upvalueindex(Leaves), i);
        lua_getfield(lua, -1, "ticks");
        ticks = std::max(ticks, static_cast<int>(lua_tointeger(lua, -1)));
        lua_pop(lua, 1);
        if (!reset) {
            lua_getfield(lua, -1, "didReset");
            reset = lua_toboolean(lua, -1);
            lua_pop(lua, 1);
        }
        if (!displayed) {
            lua_getfield(lua, -1, "display");
            displayed = lua_toboolean(lua, -1);
            lua_replace(lua, -3);
        }
        lua_pop(lua, 1);
    }
    lua_setfield(lua, 1, "display");

    host.frame.ticks = ticks;
    lua_pushboolean(lua, true);
    lua_setfield(lua, 1, "previous");
    lua_pushinteger(lua, ticks);
    lua_setfield(lua, 1, "ticks");
    if (reset) {
        ++host.frame.resets;
        lua_pushinteger(lua, host.frame.resets);
        lua_setfield(lua, 1, "resets");
    }

    for (const auto& bone : host.bones) {
        const auto parent = bone.parentWritten ? host.frame.written[bone.parent] : animated(lua, bone.parent, input);
        const auto pose = compose(parent, localPose(lua, bone, input));
        host.frame.written[bone.id] = pose;
        // The game consumes native output directly. Other hosts can still
        // read state.written with the reference Lua API.
        if (!input.poses) mirrorPose(lua, bone.id, pose);
    }
    return 0;
}

Id node(lua_State* lua, int field, std::size_t count) {
    lua_rawgeti(lua, -1, field);
    const auto value = luaL_checkinteger(lua, -1);
    lua_pop(lua, 1);
    luaL_argcheck(lua, value > 0 && value <= static_cast<lua_Integer>(count), 1, "invalid node index");
    return static_cast<Id>(value);
}

int bindHost(lua_State* lua) {
    luaL_checktype(lua, 1, LUA_TTABLE);
    auto** storage = static_cast<HostState**>(lua_newuserdatauv(lua, sizeof(HostState*), 0));
    *storage = nullptr;
    luaL_setmetatable(lua, hostType);
    const int user = lua_gettop(lua);

    lua_getfield(lua, 1, "def");
    lua_getfield(lua, -1, "count");
    const auto count = luaL_checkinteger(lua, -1);
    luaL_argcheck(lua, count > 0 && count <= 65536, 1, "invalid node count");
    lua_pop(lua, 1);
    lua_getfield(lua, -1, "localBones");
    const std::size_t size = lua_rawlen(lua, -1);
    luaL_argcheck(lua, size <= static_cast<std::size_t>(count), 1, "invalid output hierarchy");
    try {
        auto host = std::make_unique<HostState>();
        host->frame.written.resize(count + 1);
        host->bones.resize(size);
        *storage = host.release();
    } catch (const std::bad_alloc&) {
        // The Lua error unwinds through the protected call at the host.
    }
    if (!*storage) return luaL_error(lua, "could not allocate IASPal host frame");

    auto& host = **storage;
    // Keep the hierarchy check table on the Lua stack so any Lua error
    // can unwind without skipping a C++ container destructor.
    lua_createtable(lua, static_cast<int>(count), 0);
    const int seen = lua_gettop(lua);
    for (std::size_t i = 0; i < size; ++i) {
        lua_rawgeti(lua, seen - 1, i + 1);
        const Id id = node(lua, 1, count);
        const Id parent = node(lua, 2, count);
        // The validated definition is parent-first. Resolve parent output
        // ownership here, since it is invariant over the life of the profile.
        lua_rawgeti(lua, seen, parent);
        const bool parentWritten = lua_toboolean(lua, -1);
        lua_pop(lua, 2);
        lua_pushboolean(lua, true);
        lua_rawseti(lua, seen, id);
        host.bones[i] = {id, parent, parentWritten};
    }
    lua_settop(lua, user);
    lua_getfield(lua, 1, "leaves");
    host.leafCount = lua_rawlen(lua, -1);
    lua_getfield(lua, 1, "root");
    lua_getfield(lua, -1, "step");
    lua_getfield(lua, 1, "u");
    const int unit = lua_gettop(lua);
    lua_getfield(lua, unit, "input");
    lua_getfield(lua, unit, "positions");
    lua_getfield(lua, unit, "rotations");
    lua_remove(lua, unit);
    lua_getfield(lua, 1, "written");
    lua_pushcclosure(lua, advance, Written);
    return 1;
}

} // namespace

void HostFrame::setInput(const Poses& poses, const std::vector<std::size_t>& ids) noexcept {
    input_ = {&poses, &ids};
}

HostFrame::Input HostFrame::takeInput() noexcept {
    return std::exchange(input_, {});
}

void installHostKernels(lua_State* lua) {
    luaL_newmetatable(lua, hostType);
    lua_pushcfunction(lua, destroyHost);
    lua_setfield(lua, -2, "__gc");
    lua_pop(lua, 1);
    lua_pushcfunction(lua, bindHost);
    lua_setglobal(lua, "IASPalBindHost");
    static const luaL_Reg functions[] = {
        {"views", stepViews},
        {"split", stepSplit},
        {"bindOrdinary", bindOrdinary},
        {nullptr, nullptr}
    };
    luaL_newlib(lua, functions);
    lua_setglobal(lua, "IASPalHostKernels");
}

HostFrame* hostFrame(lua_State* lua, int state) {
    lua_getfield(lua, state, "step");
    HostFrame* frame = nullptr;
    if (lua_tocfunction(lua, -1) == advance && lua_getupvalue(lua, -1, Host)) {
        frame = &getHost(lua, -1)->frame;
        lua_pop(lua, 1);
    }
    lua_pop(lua, 1);
    return frame;
}

} // namespace ias::game
