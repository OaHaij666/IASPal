#include "broadphase_kernels.hpp"

#include "../solver.h"

#include <cmath>
#include <new>
#include <utility>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

namespace ias::game {
namespace {

struct Bounds {
    Vec low, high;

    bool excludes(Vec point) const {
        return point.x < low.x || point.x > high.x || point.y < low.y || point.y > high.y ||
               point.z < low.z || point.z > high.z;
    }

    bool overlaps(const Bounds &other) const {
        return low.x <= other.high.x && high.x >= other.low.x && low.y <= other.high.y &&
               high.y >= other.low.y && low.z <= other.high.z && high.z >= other.low.z;
    }

    void include(const Bounds &other) {
        if (other.low.x < low.x) low.x = other.low.x;
        if (other.low.y < low.y) low.y = other.low.y;
        if (other.low.z < low.z) low.z = other.low.z;
        if (other.high.x > high.x) high.x = other.high.x;
        if (other.high.y > high.y) high.y = other.high.y;
        if (other.high.z > high.z) high.z = other.high.z;
    }

    void expand(double margin) {
        low = low - Vec{margin, margin, margin};
        high = high + Vec{margin, margin, margin};
    }
};

int getIndex(lua_State *lua, int table, lua_Integer index) {
    lua_rawgeti(lua, table, index);
    return lua_gettop(lua);
}

int getField(lua_State *lua, int table, const char *name) {
    lua_getfield(lua, table, name);
    return lua_gettop(lua);
}

lua_Integer count(lua_State *lua, int table) {
    return static_cast<lua_Integer>(lua_rawlen(lua, table));
}

double checkedNumber(lua_State *lua, int index) {
    int number = 0;
    const auto value = lua_tonumberx(lua, index, &number);
    return number ? value : luaL_checknumber(lua, index);
}

double indexedNumber(lua_State *lua, int table, int index) {
    lua_rawgeti(lua, table, index);
    const auto value = checkedNumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

double fieldNumber(lua_State *lua, int table, const char *name) {
    lua_getfield(lua, table, name);
    const auto value = checkedNumber(lua, -1);
    lua_pop(lua, 1);
    return value;
}

bool fieldFlag(lua_State *lua, int table, const char *name) {
    const auto type = lua_getfield(lua, table, name);
    const bool flag = type != LUA_TNIL && (type != LUA_TBOOLEAN || lua_toboolean(lua, -1));
    lua_pop(lua, 1);
    return flag;
}

bool indexFlag(lua_State *lua, int table, lua_Integer index) {
    const auto type = lua_rawgeti(lua, table, index);
    const bool flag = type != LUA_TNIL && (type != LUA_TBOOLEAN || lua_toboolean(lua, -1));
    lua_pop(lua, 1);
    return flag;
}

bool fieldEquals(lua_State *lua, int table, const char *name, int expected) {
    lua_getfield(lua, table, name);
    const bool equal = lua_rawequal(lua, -1, expected);
    lua_pop(lua, 1);
    return equal;
}

void setField(lua_State *lua, int table, const char *name, int value) {
    lua_pushvalue(lua, value);
    lua_setfield(lua, table, name);
}

void setNumber(lua_State *lua, int table, const char *name, double value) {
    lua_pushnumber(lua, value);
    lua_setfield(lua, table, name);
}

void setFlag(lua_State *lua, int table, const char *name, bool value) {
    lua_pushboolean(lua, value);
    lua_setfield(lua, table, name);
}

Vec vector(lua_State *lua, int table, int start = 1) {
    lua_rawgeti(lua, table, start);
    lua_rawgeti(lua, table, start + 1);
    lua_rawgeti(lua, table, start + 2);
    const Vec value{checkedNumber(lua, -3), checkedNumber(lua, -2), checkedNumber(lua, -1)};
    lua_pop(lua, 3);
    return value;
}

Vec optionalVector(lua_State *lua, int table, Vec fallback) {
    lua_rawgeti(lua, table, 1);
    lua_rawgeti(lua, table, 2);
    lua_rawgeti(lua, table, 3);
    const Vec value{lua_toboolean(lua, -3) ? checkedNumber(lua, -3) : fallback.x,
                    lua_toboolean(lua, -2) ? checkedNumber(lua, -2) : fallback.y,
                    lua_toboolean(lua, -1) ? checkedNumber(lua, -1) : fallback.z};
    lua_pop(lua, 3);
    return value;
}

Vec readFields(lua_State *lua, int table, const char *x, const char *y, const char *z) {
    lua_getfield(lua, table, x);
    lua_getfield(lua, table, y);
    lua_getfield(lua, table, z);
    const Vec value{checkedNumber(lua, -3), checkedNumber(lua, -2), checkedNumber(lua, -1)};
    lua_pop(lua, 3);
    return value;
}

void setFields(lua_State *lua, int table, const char *x, const char *y, const char *z, Vec value) {
    setNumber(lua, table, x, value.x);
    setNumber(lua, table, y, value.y);
    setNumber(lua, table, z, value.z);
}

Bounds bounds(lua_State *lua, int table) {
    return {vector(lua, table), vector(lua, table, 4)};
}

bool overlaps(lua_State *lua, int row, const Bounds &box) {
    return indexedNumber(lua, row, 1) <= box.high.x && indexedNumber(lua, row, 4) >= box.low.x &&
           indexedNumber(lua, row, 2) <= box.high.y && indexedNumber(lua, row, 5) >= box.low.y &&
           indexedNumber(lua, row, 3) <= box.high.z && indexedNumber(lua, row, 6) >= box.low.z;
}

void storeBound(lua_State *lua, int table, int index, double value) {
    lua_pushnumber(lua, value);
    lua_rawseti(lua, table, index);
}

void storeBounds(lua_State *lua, int table, const Bounds &box) {
    storeBound(lua, table, 1, box.low.x);
    storeBound(lua, table, 2, box.low.y);
    storeBound(lua, table, 3, box.low.z);
    storeBound(lua, table, 4, box.high.x);
    storeBound(lua, table, 5, box.high.y);
    storeBound(lua, table, 6, box.high.z);
}

int updateColliderBounds(lua_State *lua) {
    const auto id = luaL_checkinteger(lua, 2);
    const auto allBounds = getField(lua, 1, "fat");
    const auto fat = getIndex(lua, allBounds, id);
    auto box = bounds(lua, 3);
    if (indexFlag(lua, fat, 1)) {
        const auto cached = bounds(lua, fat);
        if (!(box.low.x < cached.low.x || box.low.y < cached.low.y || box.low.z < cached.low.z ||
              box.high.x > cached.high.x || box.high.y > cached.high.y || box.high.z > cached.high.z))
            return 0;
    }
    const auto clock = getField(lua, 1, "clockGuard");
    const double margin = lua_toboolean(lua, clock) && fieldFlag(lua, clock, "fixed") ? .005 : .015;
    box.expand(margin);
    storeBounds(lua, fat, box);
    lua_getfield(lua, 1, "generation");
    lua_pushinteger(lua, 1);
    lua_arith(lua, LUA_OPADD);
    lua_setfield(lua, 1, "generation");
    return 0;
}

Vec rotate(Vec q, double w, Vec v) {
    const auto [a, b, c] = q.cross(v) * 2;
    return {v.x + w * a + q.y * c - q.z * b,
            v.y + w * b + q.z * a - q.x * c,
            v.z + w * c + q.x * b - q.y * a};
}

int edgeFrame(lua_State *lua) {
    updateAnimatedEdge(lua, 1, 2, 3, 4);
    return 0;
}

bool escapedParticleBounds(lua_State *lua, int row, bool checkOld, const Bounds *cached) {
    const Bounds allowed = cached ? *cached : Bounds{readFields(lua, row, "minX", "minY", "minZ"),
                                                      readFields(lua, row, "maxX", "maxY", "maxZ")};
    if (allowed.excludes(vector(lua, row)))
        return true;
    if (!checkOld)
        return false;
    const auto before = getField(lua, row, "before");
    const bool escaped = indexFlag(lua, before, 1) && allowed.excludes(vector(lua, before));
    lua_pop(lua, 1);
    return escaped;
}

Bounds buildParticleBounds(lua_State *lua, int row, const Bounds &previous, Bounds &allowed) {
    const auto old = getField(lua, row, "before");
    const auto box = getField(lua, row, "box");
    const auto current = vector(lua, row);
    Bounds swept{optionalVector(lua, old, current), current};
    if (swept.low.x > swept.high.x) std::swap(swept.low.x, swept.high.x);
    if (swept.low.y > swept.high.y) std::swap(swept.low.y, swept.high.y);
    if (swept.low.z > swept.high.z) std::swap(swept.low.z, swept.high.z);
    swept.expand(.015);
    allowed = swept;
    setFields(lua, row, "minX", "minY", "minZ", swept.low);
    setFields(lua, row, "maxX", "maxY", "maxZ", swept.high);
    swept.expand(fieldNumber(lua, row, "r"));
    if (lua_toboolean(lua, box))
        storeBounds(lua, box, swept);
    const auto segment = getField(lua, row, "segmentBox");
    if (lua_toboolean(lua, segment)) {
        auto combined = previous;
        combined.include(swept);
        storeBounds(lua, segment, combined);
    }
    lua_pop(lua, 3);
    return swept;
}

Bounds buildChainBounds(lua_State *lua, int chain, lua_Integer particles, Bounds *cached) {
    Bounds whole{}, previous{};
    for (lua_Integer i = 1; i <= particles; ++i) {
        const auto row = getIndex(lua, 1, i);
        previous = buildParticleBounds(lua, row, previous, cached[i]);
        if (i == 1) whole = previous;
        else whole.include(previous);
        lua_pop(lua, 1);
    }
    if (particles != 0)
        storeBounds(lua, chain, whole);
    cached[0] = whole;
    return whole;
}

void buildGroup(lua_State *lua, int group, int collider, int clock, int layoutIndex, lua_Integer id) {
    if (lua_toboolean(lua, clock) && indexFlag(lua, clock, id))
        setFlag(lua, clock, "fixed", true);
    const auto entries = count(lua, group);
    lua_createtable(lua, static_cast<int>(entries), 0);
    const auto layout = lua_gettop(lua);
    for (lua_Integer j = 1; j <= entries; ++j) {
        lua_rawgeti(lua, group, j);
        const auto member = luaL_checkinteger(lua, -1);
        lua_pop(lua, 1);
        const auto node = member > 0 ? member : -member;
        const auto a = getIndex(lua, 1, node - 1);
        const auto b = getIndex(lua, 1, node);
        const bool edge = member > 0;
        lua_createtable(lua, 0, 10);
        const auto pair = lua_gettop(lua);
        lua_pushinteger(lua, node);
        lua_setfield(lua, pair, "node");
        setField(lua, pair, "collider", collider);
        setField(lua, pair, "group", group);
        setFlag(lua, pair, "useEdge", edge);
        setFlag(lua, pair, "moveParent", edge && node > 2);
        lua_getfield(lua, a, "r");
        lua_setfield(lua, pair, "rA");
        lua_getfield(lua, b, "r");
        lua_setfield(lua, pair, "rB");
        setField(lua, pair, "a", a);
        setField(lua, pair, "b", b);
        lua_getfield(lua, b, edge ? "segmentBox" : "box");
        lua_setfield(lua, pair, "box");
        lua_rawseti(lua, layout, j);
        lua_pop(lua, 2);
    }
    lua_replace(lua, layoutIndex);
}

bool groupWasHit(lua_State *lua, int hits, int group, int tick) {
    lua_pushvalue(lua, group);
    lua_rawget(lua, hits);
    const bool hit = lua_rawequal(lua, -1, tick);
    lua_pop(lua, 1);
    return hit;
}

lua_Integer collectActiveGroups(lua_State *lua, int active, Bounds whole) {
    const auto layouts = getField(lua, 1, "contactGroups");
    if (!lua_toboolean(lua, layouts)) {
        lua_newtable(lua);
        lua_replace(lua, layouts);
        setField(lua, 1, "contactGroups", layouts);
    }
    const auto groups = getField(lua, 1, "groups");
    const auto allBounds = getField(lua, 2, "fat");
    const auto clock = getField(lua, 2, "clockGuard");
    const auto hits = getField(lua, 1, "hits");
    const auto tick = getField(lua, 1, "tick");
    lua_Integer used = 0;
    const auto groupCount = count(lua, groups);
    for (lua_Integer i = 1; i <= groupCount; ++i) {
        const auto group = getIndex(lua, groups, i);
        const auto collider = getField(lua, group, "collider");
        const auto id = luaL_checkinteger(lua, collider);
        const auto fat = getIndex(lua, allBounds, id);
        const bool unbounded = !indexFlag(lua, fat, 1);
        const auto box = unbounded ? Bounds{} : bounds(lua, fat);
        if (unbounded || groupWasHit(lua, hits, group, tick) || whole.overlaps(box)) {
            const auto layout = getIndex(lua, layouts, i);
            if (!lua_toboolean(lua, layout)) {
                // A fixed and a display clock keep independent witnesses.
                buildGroup(lua, group, collider, clock, layout, id);
                lua_pushvalue(lua, layout);
                lua_rawseti(lua, layouts, i);
            }
            const auto pairs = count(lua, layout);
            for (lua_Integer j = 1; j <= pairs; ++j) {
                const auto pair = getIndex(lua, layout, j);
                bool selected = unbounded;
                if (!selected) {
                    const auto edge = getField(lua, pair, "box");
                    selected = overlaps(lua, edge, box);
                    lua_pop(lua, 1);
                }
                if (selected || (fieldEquals(lua, pair, "tick", tick) &&
                                 (fieldFlag(lua, pair, "t") || fieldFlag(lua, pair, "pointV")))) {
                    lua_rawseti(lua, active, ++used);
                } else {
                    lua_pop(lua, 1);
                }
            }
        }
        lua_settop(lua, tick);
    }
    return used;
}

int activeContacts(lua_State *lua) {
    luaL_checkstack(lua, 24, "IAS broadphase");
    const bool hasStart = lua_toboolean(lua, 3);
    const auto first = hasStart ? luaL_checkinteger(lua, 3) : 1;
    const auto particles = count(lua, 1);
    const auto chain = getField(lua, 1, "bounds");
    const auto generation = getField(lua, 2, "generation");
    bool rebuild = !lua_toboolean(lua, chain);
    const auto cacheSize = (static_cast<std::size_t>(particles) + 1) * sizeof(Bounds);
    Bounds *cached = nullptr;
    if (!rebuild) {
        // The chain table is replaced on a reset. Its weak-key cache follows
        // that lifetime and never retains obsolete particle bounds.
        lua_pushvalue(lua, chain);
        lua_rawget(lua, lua_upvalueindex(1));
        if (lua_rawlen(lua, -1) == cacheSize)
            cached = static_cast<Bounds *>(lua_touserdata(lua, -1));
        lua_pop(lua, 1);
        const bool checkOld = !hasStart && fieldFlag(lua, 1, "unchecked");
        for (auto i = first; i <= particles && !rebuild; ++i) {
            const auto row = getIndex(lua, 1, i);
            rebuild = escapedParticleBounds(lua, row, checkOld, cached ? &cached[i] : nullptr);
            lua_pop(lua, 1);
        }
        lua_pushnil(lua);
        lua_setfield(lua, 1, "unchecked");
        if (!rebuild && fieldEquals(lua, 1, "generation", generation)) {
            lua_getfield(lua, 1, "active");
            return 1;
        }
    }
    setField(lua, 1, "generation", generation);
    // Collider revisions can change neighbours even when the cloth bounds hold.
    if (!lua_toboolean(lua, chain)) {
        lua_createtable(lua, 6, 0);
        lua_replace(lua, chain);
        setField(lua, 1, "bounds", chain);
    }
    if (rebuild && !cached) {
        lua_pushvalue(lua, chain);
        cached = new (lua_newuserdatauv(lua, cacheSize, 0)) Bounds[static_cast<std::size_t>(particles) + 1];
        lua_rawset(lua, lua_upvalueindex(1));
    }
    const auto whole = rebuild ? buildChainBounds(lua, chain, particles, cached) :
                       cached ? cached[0] : particles ? bounds(lua, chain) : Bounds{};
    const auto active = getField(lua, 1, "active");
    const auto used = collectActiveGroups(lua, active, whole);
    const auto oldCount = count(lua, active);
    for (auto i = used + 1; i <= oldCount; ++i) {
        lua_pushnil(lua);
        lua_rawseti(lua, active, i);
    }
    lua_pushvalue(lua, active);
    lua_pushboolean(lua, true);
    return 2;
}
}

void updateAnimatedEdge(lua_State *lua, int row, int joint, int parent, int target) {
    const auto saved = lua_gettop(lua);
    const auto parentVersion = getField(lua, parent, "version");
    const auto targetVersion = getField(lua, target, "version");
    const bool cached = lua_toboolean(lua, parentVersion) && lua_toboolean(lua, targetVersion) &&
        fieldEquals(lua, row, "parentVersion", parentVersion) && fieldEquals(lua, row, "targetVersion", targetVersion);
    if (cached) {
        lua_settop(lua, saved);
        return;
    }
    setField(lua, row, "parentVersion", parentVersion);
    setField(lua, row, "targetVersion", targetVersion);

    const auto delta = vector(lua, target) - vector(lua, parent);
    const auto length = std::sqrt(delta.squared());
    setNumber(lua, row, "length", length);
    const auto direction = length >= 1.e-7 ? Vec{delta.x / length, delta.y / length, delta.z / length} : Vec{0, 0, 1};
    setFields(lua, row, "ux", "uy", "uz", direction);

    const bool hasHinge = indexFlag(lua, joint, 11);
    const bool hasReference = indexFlag(lua, joint, 8);
    auto reference = direction;
    if (hasHinge || hasReference) {
        const auto q = vector(lua, parent, 4);
        const auto w = indexedNumber(lua, parent, 7);
        if (hasHinge)
            setFields(lua, row, "ax", "ay", "az", rotate(q, w, vector(lua, joint, 14)));
        if (hasReference) {
            reference = rotate(q, w, vector(lua, joint, 8));
            const auto squared = reference.squared();
            reference = squared < 1.e-14 ? direction : reference * (1 / std::sqrt(squared));
        }
    }
    setFields(lua, row, "rx", "ry", "rz", reference);
    if (hasReference && !hasHinge && !fieldFlag(lua, row, "ax")) {
        const auto change = reference - direction;
        const auto error = std::abs(change.x) + std::abs(change.y) + std::abs(change.z);
        setNumber(lua, row, "freeDot", indexedNumber(lua, joint, 4) + 5 * error + 1.e-9);
    }
    lua_settop(lua, saved);
}

void installBroadphaseKernels(lua_State *lua) {
    const luaL_Reg methods[] = {{"updateColliderBounds", updateColliderBounds}, {"edgeFrame", edgeFrame},
                                {nullptr, nullptr}};
    luaL_newlib(lua, methods);
    lua_newtable(lua);
    lua_newtable(lua);
    lua_pushliteral(lua, "k");
    lua_setfield(lua, -2, "__mode");
    lua_setmetatable(lua, -2);
    lua_pushcclosure(lua, activeContacts, 1);
    lua_setfield(lua, -2, "activeContacts");
    lua_setglobal(lua, "IASPalBroadphaseKernels");
}
}
