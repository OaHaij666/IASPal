// Sample source and authored bones in the private Lua 5.4.7 solver state.
// Shared table identity and revisions remain visible to the reference clock.
#include "sampling_kernels.hpp"
#include "../solver.h"

#include <array>
#include <cmath>
#include <cstddef>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lgc.h>
#include <lobject.h>
#include <lstate.h>
#include <ltable.h>
}

static_assert(LUA_VERSION_RELEASE_NUM == 50407);

namespace ias::game {
namespace {

using Seven = std::array<double, 7>;

const TValue* cell(Table* row, lua_Integer index) {
    return index > 0 && static_cast<lua_Unsigned>(index) <= row->alimit ?
        row->array + index - 1 : luaH_getint(row, index);
}

Table* table(lua_State* lua, int row) {
    const auto* value = s2v(lua->ci->func.p + row);
    if (!ttistable(value))
        luaL_error(lua, "IASPal sampling expected a table");
    return hvalue(value);
}

double number(lua_State* lua, Table* row, unsigned index) {
    const auto* value = cell(row, index);
    if (!ttisnumber(value))
        luaL_error(lua, "IASPal sampling expected a numeric pose value");
    return nvalue(value);
}

void set(lua_State* lua, Table* row, unsigned index, double number) {
    TValue value;
    setfltvalue(&value, number);
    if (index <= row->alimit) {
        setobj2t(lua, row->array + index - 1, &value);
    } else {
        luaH_setint(lua, row, index, &value);
    }
}

Seven readFrame(lua_State* lua, int row) {
    const auto t = table(lua, row);
    return {number(lua,t,1), number(lua,t,2), number(lua,t,3), number(lua,t,4),
            number(lua,t,5), number(lua,t,6), number(lua,t,7)};
}

void writeFrame(lua_State* lua, int row, const Seven& value) {
    const auto t = table(lua, row);
    for (unsigned i = 0; i < value.size(); ++i)
        set(lua, t, i+1, value[i]);
}

Vec point(const Seven& r) {
    return {r[0],r[1],r[2]};
}

Quat orientation(const Seven& r) {
    return {r[3],r[4],r[5],r[6]};
}

Vec readPoint(lua_State* lua, int row) {
    const auto t = table(lua, row);
    return {number(lua,t,1),number(lua,t,2),number(lua,t,3)};
}

Quat readRotation(lua_State* lua, int row, unsigned first) {
    const auto t = table(lua, row);
    return {number(lua,t,first),number(lua,t,first+1),number(lua,t,first+2),number(lua,t,first+3)};
}

void writePoint(lua_State* lua, int row, Vec p) {
    auto* t = table(lua, row);
    set(lua,t,1,p.x); set(lua,t,2,p.y); set(lua,t,3,p.z);
}

void writeRotation(lua_State* lua, int row, Quat q, unsigned first = 1) {
    auto* t = table(lua, row);
    set(lua,t,first,q.x); set(lua,t,first+1,q.y); set(lua,t,first+2,q.z); set(lua,t,first+3,q.w);
}

bool matches(lua_State* lua, int row, Quat q) {
    const auto t = table(lua, row);
    const std::array<double,4> values{q.x,q.y,q.z,q.w};
    for (unsigned i = 0; i < values.size(); ++i) {
        const auto* entry = cell(t, i+1);
        if (!ttisnumber(entry) || nvalue(entry) != values[i])
            return false;
    }
    return true;
}

Pose transform(Vec origin, Quat rotation, Vec position, Quat orient) {
    const auto [i,j,k,w] = rotation;
    const auto [x,y,z] = position;
    const auto [a,b,c] = Vec{i,j,k}.cross(position) * 2;
    return {{origin.x+x+w*a+j*c-k*b, origin.y+y+w*b+k*a-i*c, origin.z+z+w*c+i*b-j*a},
            rotation*orient};
}

int field(lua_State* lua, int row, const char* key) {
    lua_getfield(lua, row, key);
    return lua_gettop(lua);
}

int entry(lua_State* lua, int row, lua_Integer index) {
    lua_rawgeti(lua, row, index);
    return lua_gettop(lua);
}

int tableEntry(lua_State* lua, int row, lua_Integer index) {
    const auto value = entry(lua, row, index);
    if (!lua_toboolean(lua, value)) {
        lua_pop(lua, 1);
        lua_createtable(lua, 7, 1);
    }
    return value;
}

void assign(lua_State* lua, int row, lua_Integer index, int source) {
    lua_pushvalue(lua, source);
    lua_rawseti(lua, row, index);
}

lua_Integer index(lua_State* lua, int row, lua_Integer offset) {
    const auto* value = cell(table(lua, row), offset);
    if (ttisinteger(value))
        return ivalue(value);
    // Keep integer-valued float keys valid for JSON converted to Lua.
    lua_rawgeti(lua, row, offset);
    const auto id = luaL_checkinteger(lua, -1);
    lua_pop(lua, 1);
    return id;
}

bool has(lua_State* lua, int row, lua_Integer key) {
    const auto value = entry(lua, row, key);
    const bool present = lua_toboolean(lua, value);
    lua_pop(lua, 1);
    return present;
}

int buffer(lua_State* lua, int buffers, int warm, int previous, int fixed) {
    lua_rawgeti(lua, buffers, lua_tointeger(lua, warm));
    const int poses = lua_gettop(lua);
    const auto usable = [&] {
        return lua_toboolean(lua, poses) && !lua_rawequal(lua, poses, previous) && !lua_rawequal(lua, poses, fixed);
    };
    if (lua_toboolean(lua, warm) && usable())
        return poses;

    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, buffers));
    for (lua_Integer i = 1; i <= count; ++i) {
        lua_pop(lua, 1);
        lua_rawgeti(lua, buffers, i);
        if (usable())
            return poses;
    }
    return luaL_error(lua, "IASPal sampling ran out of idle animation buffers");
}

bool close(const Seven& shared, const Seven& observed) {
    for (unsigned i = 0; i < shared.size(); ++i) {
        const auto delta = std::abs(shared[i] - observed[i]);
        if (delta <= 1.e-6)
            continue;
        if (i >= 3 || !(delta <= 1.e-4 && delta <= std::abs(shared[i])*0x1p-22))
            return false;
    }
    return true;
}

struct Sources {
    int current, last, input, captured, names, donors, raw, rotations, drivers, frame;
    bool capture, stationary;
};

void sampleSources(lua_State* lua, Sources& state, int nodes) {
    const int top = lua_gettop(lua);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, nodes));
    for (lua_Integer i = 1; i <= count; ++i) {
        const auto n = index(lua, nodes, i);
        const auto result = tableEntry(lua, state.current, n);
        const auto input = state.captured ? entry(lua, state.captured, n) : 0;
        const bool hasInput = input && lua_toboolean(lua, input);
        auto value = readFrame(lua, hasInput ? input : entry(lua, state.input, n));
        const auto name = state.names ? entry(lua, state.names, n) : 0;
        const bool shared = name && lua_toboolean(lua, name);
        if (shared) {
            const auto raw = hasInput ? input : tableEntry(lua, state.raw, n);
            if (!hasInput) {
                writeFrame(lua, raw, value);
                assign(lua, state.raw, n, raw);
                if (state.capture)
                    assign(lua, state.captured, n, raw);
            }
            lua_pushvalue(lua, name);
            lua_rawget(lua, state.donors);
            if (!lua_toboolean(lua, -1)) {
                lua_pushvalue(lua, name);
                lua_pushvalue(lua, raw);
                lua_rawset(lua, state.donors);
            } else {
                const auto donor = readFrame(lua, lua_gettop(lua));
                if (close(donor, value))
                    value = donor;
            }
        }
        const auto previous = state.last ? entry(lua, state.last, n) : 0;
        const bool unchanged = previous && lua_toboolean(lua, previous) && value == readFrame(lua, previous);
        if (unchanged) {
            lua_getfield(lua, previous, "version");
        } else {
            lua_pushvalue(lua, state.frame);
            state.stationary = false;
        }
        writeFrame(lua, result, value);
        lua_setfield(lua, result, "version");
        if (state.capture && !hasInput && !shared)
            assign(lua, state.captured, n, state.stationary ? previous : result);
        if (has(lua, state.drivers, n)) {
            const auto row = tableEntry(lua, state.rotations, n);
            writeRotation(lua, row, orientation(value));
            assign(lua, state.rotations, n, row);
        }
        assign(lua, state.current, n, result);
        lua_settop(lua, top);
    }
}

void sampleExternal(lua_State* lua, Sources& state, int nodes) {
    const int top = lua_gettop(lua);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, nodes));
    for (lua_Integer i = 1; i <= count; ++i) {
        const auto n = index(lua, nodes, i);
        const auto q = readRotation(lua, entry(lua, state.input, n), 4);
        const auto row = tableEntry(lua, state.rotations, n);
        if (!matches(lua, row, q))
            state.stationary = false;
        writeRotation(lua, row, q);
        assign(lua, state.rotations, n, row);
        lua_settop(lua, top);
    }
}

struct Descendants {
    int input, output, localRotation, passive, rules, scratch, frame;
    bool garment;
};

void composeBone(lua_State* lua, const Descendants& s, int bone, int version) {
    const auto id = index(lua, bone, 1);
    const auto parent = index(lua, bone, 2);
    auto p = readPoint(lua, entry(lua, bone, 3));
    auto q = readRotation(lua, entry(lua, bone, 4), 1);
    if (has(lua, bone, 7)) {
        const auto live = entry(lua, s.passive, id);
        const auto base = readFrame(lua, entry(lua, s.input, parent));
        const auto world = readFrame(lua, entry(lua, s.input, id));
        const auto inv = orientation(base).inverse();
        const auto local = transform({}, inv, point(world)-point(base), orientation(world));
        writePoint(lua, s.scratch, local.p);
        writeRotation(lua, s.scratch, local.q, 4);
        writePoint(lua, entry(lua, live, 1), local.p);
        writeRotation(lua, entry(lua, live, 2), local.q);
        p = local.p;
        q = local.q;
    }
    if (!s.garment && has(lua, bone, 5)) {
        const auto ruleId = index(lua, bone, 5);
        lua_pushvalue(lua, lua_upvalueindex(2));
        lua_pushvalue(lua, 1);
        lua_rawgeti(lua, s.rules, ruleId);
        lua_call(lua, 2, 1);
        q = q * readRotation(lua, lua_gettop(lua), 1);
        const auto stored = tableEntry(lua, s.localRotation, id);
        writeRotation(lua, stored, q);
        assign(lua, s.localRotation, id, stored);
    }
    const auto base = readFrame(lua, entry(lua, s.output, parent));
    const auto value = transform(point(base), orientation(base), p, q);
    const auto row = tableEntry(lua, s.output, id);
    writePoint(lua, row, value.p);
    writeRotation(lua, row, value.q, 4);
    lua_pushvalue(lua, version);
    lua_setfield(lua, row, "version");
    assign(lua, s.output, id, row);
}

void sampleDescendants(lua_State* lua, const Descendants& s, int groups) {
    const int top = lua_gettop(lua);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, groups));
    for (lua_Integer i = 1; i <= count; ++i) {
        const auto group = entry(lua, groups, i);
        const auto bones = field(lua, group, "bones");
        const auto size = static_cast<lua_Integer>(lua_rawlen(lua, bones));
        if (size > 0) {
            const auto first = entry(lua, s.output, index(lua, entry(lua, bones, 1), 1));
            const bool driven = lua_toboolean(lua, field(lua, group, "driven"));
            const int version = lua_gettop(lua);
            if (driven) {
                lua_pushvalue(lua, s.frame);
                lua_replace(lua, version);
            } else {
                const auto parent = index(lua, group, 1);
                lua_getfield(lua, entry(lua, s.output, parent), "version");
                lua_replace(lua, version);
                lua_settop(lua, version);
            }
            bool cached = false;
            if (lua_toboolean(lua, first)) {
                cached = lua_rawequal(lua, field(lua, first, "version"), version);
                lua_pop(lua, 1);
            }
            if (!cached) {
                for (lua_Integer j = 1; j <= size; ++j) {
                    composeBone(lua, s, entry(lua, bones, j), version);
                    lua_settop(lua, version);
                }
            }
        }
        lua_settop(lua, top);
    }
}

int sample(lua_State* lua) {
    lua_settop(lua, 2);
    // Reserve room for the nested lookup stack, including bind callbacks.
    luaL_checkstack(lua, 64, "IASPal sample stack");
    const int def = field(lua, 1, "def");
    const int previous = field(lua, 1, "previous");
    const bool hasPrevious = !lua_isnil(lua, previous);
    const int fixed = field(lua, 1, "lastFixed");
    const int warm = field(lua, 1, "warmSlot");
    const int buffers = field(lua, 1, "samples");
    const int poses = buffer(lua, buffers, warm, previous, fixed);
    const auto frame = field(lua, 1, "frame");
    lua_pushinteger(lua, luaL_checkinteger(lua, frame)+1);
    lua_replace(lua, frame);
    lua_pushvalue(lua, frame);
    lua_setfield(lua, 1, "frame");
    const auto passive = field(lua, 1, "passive");
    const auto captured = field(lua, 1, "sampledInputs");
    const bool hasCaptured = lua_toboolean(lua, captured);
    const bool capture = hasCaptured && lua_toboolean(lua, field(lua, captured, "capture"));
    const auto unit = field(lua, 1, "u");
    const auto inputs = field(lua, unit, "input");
    const auto rotations = field(lua, 1, "rotations");
    const auto drivers = field(lua, 1, "driverNodes");
    const auto links = field(lua, def, "links");
    int names = 0, donors = 0, raw = 0;
    if (lua_toboolean(lua, 2) && lua_toboolean(lua, field(lua, 2, "components")) &&
        lua_toboolean(lua, links) && has(lua, links, 1) && !lua_toboolean(lua, field(lua, def, "dynamic"))) {
        lua_pushvalue(lua, lua_upvalueindex(1));
        lua_pushvalue(lua, 1);
        lua_pushvalue(lua, 2);
        lua_call(lua, 2, 2);
        if (lua_toboolean(lua, -2)) {
            donors = lua_gettop(lua);
            names = donors-1;
            raw = field(lua, 1, "rawSources");
        }
    }
    int sources = field(lua, 1, "sampleSources");
    if (!lua_toboolean(lua, sources))
        sources = field(lua, def, "sources");
    Sources state{poses, hasPrevious ? previous : 0, inputs, hasCaptured ? captured : 0,
                  names, donors, raw, rotations, drivers, frame,
                  capture, hasPrevious && !lua_toboolean(lua, passive)};
    sampleSources(lua, state, sources);
    sampleExternal(lua, state, field(lua, 1, "externalDrivers"));
    if (state.stationary) {
        lua_pushvalue(lua, previous);
        return 1;
    }
    const Descendants descendants{inputs, poses, field(lua, 1, "localRot"), passive,
                                  field(lua, def, "rules"), field(lua, unit, "scratch"), frame,
                                  lua_toboolean(lua, field(lua, 1, "garment")) != 0};
    sampleDescendants(lua, descendants, field(lua, 1, "poseGroups"));
    if (lua_toboolean(lua, warm)) {
        const auto index = lua_tointeger(lua, warm);
        if (index < 5)
            lua_pushinteger(lua, index+1);
        else
            lua_pushnil(lua);
        lua_setfield(lua, 1, "warmSlot");
    }
    lua_pushvalue(lua, poses);
    return 1;
}

int bindSample(lua_State* lua) {
    luaL_checktype(lua, 1, LUA_TFUNCTION);
    luaL_checktype(lua, 2, LUA_TFUNCTION);
    lua_settop(lua, 2);
    lua_pushcclosure(lua, sample, 2);
    return 1;
}

Quat normalized(Quat q) {
    const auto [x,y,z,w] = q;
    const auto length = std::sqrt(x*x+y*y+z*z+w*w);
    if (length < 1.e-8)
        return {};
    return {x/length,y/length,z/length,w/length};
}

int storePosition(lua_State* lua, int positions, lua_Integer node, Vec position) {
    lua_createtable(lua, 3, 0);
    const int row = lua_gettop(lua);
    writePoint(lua, row, position);
    assign(lua, positions, node, row);
    return row;
}

int storeRotation(lua_State* lua, int rotations, lua_Integer node, Quat q) {
    lua_createtable(lua, 4, 0);
    const int row = lua_gettop(lua);
    writeRotation(lua, row, normalized(q));
    assign(lua, rotations, node, row);
    return row;
}

void inherit(lua_State* lua, int scratch, int resolved, lua_Integer node, int parent, Vec p, Quat q) {
    const auto world = tableEntry(lua, scratch, node);
    assign(lua, scratch, node, world);
    const auto frame = readFrame(lua, parent);
    const auto local = transform(point(frame), orientation(frame), p, q);
    writePoint(lua, world, local.p);
    writeRotation(lua, world, local.q, 4);
    assign(lua, resolved, node, world);
}

void replayPose(lua_State* lua, int bones, int indices, int replay, int positions, int rotations) {
    lua_pushnil(lua);
    lua_setfield(lua, 5, "replay");
    const int top = lua_gettop(lua);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, bones));
    for (lua_Integer i = 1; i <= count; ++i) {
        const auto node = index(lua, entry(lua, bones, i), 1);
        const auto slot = index(lua, indices, node);
        assign(lua, positions, node, entry(lua, replay, slot));
        assign(lua, rotations, node, entry(lua, replay, -slot));
        lua_settop(lua, top);
    }
}

int writePose(lua_State* lua) {
    lua_settop(lua, 5);
    luaL_checkstack(lua, 32, "IASPal pose write stack");
    const auto resolved = field(lua, 1, "written");
    const auto bones = field(lua, field(lua, 1, "def"), "localBones");
    const auto unit = field(lua, 1, "u");
    const auto positions = field(lua, unit, "positions");
    const auto rotations = field(lua, unit, "rotations");
    const int indices = lua_toboolean(lua, 5) ? field(lua, 5, "outputMap") : 0;
    int writes = 0;
    if (indices && lua_toboolean(lua, indices)) {
        const auto replay = field(lua, 5, "replay");
        if (lua_toboolean(lua, replay)) {
            replayPose(lua, bones, indices, replay, positions, rotations);
            return 0;
        }
        writes = field(lua, 5, "writes");
        if (!lua_toboolean(lua, writes)) {
            lua_pop(lua, 1);
            lua_newtable(lua);
        }
        lua_pushvalue(lua, writes);
        lua_setfield(lua, 5, "writes");
    }
    const auto passive = field(lua, 1, "passive");
    const auto scratch = field(lua, 1, "inherited");
    const auto localRotation = field(lua, 1, "localRot");
    const int top = lua_gettop(lua);
    const auto count = static_cast<lua_Integer>(lua_rawlen(lua, bones));
    for (lua_Integer i = 1; i <= count; ++i) {
        const auto bone = entry(lua, bones, i);
        const auto node = index(lua, bone, 1);
        const auto parent = index(lua, bone, 2);
        const auto inherited = entry(lua, resolved, parent);
        const bool hasParent = lua_toboolean(lua, inherited);
        const auto driven = entry(lua, 3, node);
        if (has(lua, bone, 7)) {
            if (hasParent) {
                const auto live = entry(lua, passive, node);
                const auto q = entry(lua, localRotation, node);
                inherit(lua, scratch, resolved, node, inherited,
                        readPoint(lua, entry(lua, live, 1)),
                        readRotation(lua, lua_toboolean(lua, q) ? q : entry(lua, live, 2), 1));
            } else {
                assign(lua, resolved, node, inherited);
            }
        } else if (lua_toboolean(lua, driven)) {
            int frame = inherited;
            if (!hasParent) {
                if (lua_toboolean(lua, 4))
                    frame = entry(lua, 4, node);
                if (!lua_toboolean(lua, frame))
                    frame = entry(lua, 2, parent);
            }
            const auto pose = readFrame(lua, frame);
            const auto q = orientation(pose).inverse();
            const auto position = q.rotate(readPoint(lua, driven)-point(pose));
            const auto p = storePosition(lua, positions, node, position);
            const auto r = storeRotation(lua, rotations, node, q*readRotation(lua, driven, 4));
            if (writes) {
                const auto slot = index(lua, indices, node);
                assign(lua, writes, slot, p);
                assign(lua, writes, -slot, r);
            }
            assign(lua, resolved, node, driven);
        } else {
            const auto p = readPoint(lua, entry(lua, bone, 3));
            const auto source = entry(lua, localRotation, node);
            const auto q = readRotation(lua, lua_toboolean(lua, source) ? source : entry(lua, bone, 4), 1);
            storePosition(lua, positions, node, p);
            storeRotation(lua, rotations, node, q);
            if (hasParent) {
                inherit(lua, scratch, resolved, node, inherited, p, q);
            } else {
                lua_pushnil(lua);
                lua_rawseti(lua, resolved, node);
            }
        }
        lua_settop(lua, top);
    }
    if (writes) {
        lua_getfield(lua, 5, "history");
        lua_setfield(lua, 5, "published");
    }
    return 0;
}

} // namespace

void installSamplingKernels(lua_State* lua) {
    lua_pushcfunction(lua, bindSample);
    lua_setglobal(lua, "IASPalBindSampleKernel");
    lua_pushcfunction(lua, writePose);
    lua_setglobal(lua, "IASPalWritePose");
}

} // namespace ias::game
