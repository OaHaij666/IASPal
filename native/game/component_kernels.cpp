#include "component_kernels.hpp"

#include <array>
#include <cstddef>

extern "C" {
#include <lauxlib.h>
#include <lua.h>

// The solver owns a private Lua 5.4.7 state. History values stay in that
// state and may be numbers, integer IDs, booleans, or absent rows.
#include <lgc.h>
#include <lobject.h>
#include <lstate.h>
#include <ltable.h>
#include <lvm.h>
}

static_assert(LUA_VERSION_RELEASE_NUM == 50407);

namespace ias::game {
namespace {

enum Field : unsigned { Node, RequestX, RequestY, RequestZ, Vx, Vy, Vz };
constexpr std::array keys{"node", "requestX", "requestY", "requestZ", "vx", "vy", "vz"};

// The private solver owns dense particle arrays and versioned history rows.
constexpr lua_Integer historyWidth(bool display) { return display ? 6 : 9; }

const TValue* argument(lua_State* lua, int index)
{
    return s2v(lua->ci->func.p + index);
}

Table* table(lua_State* lua, const TValue* value)
{
    if (!ttistable(value)) luaL_error(lua, "IASPal component history expected a table");
    return hvalue(value);
}

TString* fieldKey(lua_State* lua, Field field)
{
    auto* closure = clCvalue(s2v(lua->ci->func.p));
    return tsvalue(&closure->upvalue[field]);
}

const TValue* field(lua_State* lua, Table* row, Field key)
{
    return luaH_getshortstr(row, fieldKey(lua, key));
}

const TValue* get(Table* row, lua_Integer index)
{
    return luaH_getint(row, index);
}

Table* rowAt(lua_State* lua, Table* rows, lua_Integer index)
{
    return table(lua, get(rows, index));
}

lua_Integer node(lua_State* lua, Table* row)
{
    const auto* key = field(lua, row, Node);
    if (ttisinteger(key)) return ivalue(key);
    lua_Integer result{};
    if (!ttisfloat(key) || !luaV_flttointeger(fltvalue(key), &result, F2Ieq))
        luaL_error(lua, "IASPal component history expected an integral node ID");
    return result;
}

void set(lua_State* lua, Table* row, lua_Integer index, const TValue* source)
{
    TValue value;
    // Internal absent/tombstone tags must never be copied into a Lua table.
    if (ttisnil(source)) setnilvalue(&value);
    else setobj(lua, &value, source);
    luaH_setint(lua, row, index, &value);
    luaC_barrierback(lua, obj2gco(row), &value);
}

void setField(lua_State* lua, Table* row, Field key, const TValue* source)
{
    TValue value;
    if (ttisnil(source)) setnilvalue(&value);
    else setobj(lua, &value, source);
    auto* name = fieldKey(lua, key);
    const auto* old = luaH_getshortstr(row, name);
    if (isabstkey(old)) {
        TValue field;
        setsvalue(lua, &field, name);
        luaH_finishset(lua, row, &field, old, &value);
        luaC_barrierback(lua, obj2gco(row), &field);
    } else {
        setobj2t(lua, const_cast<TValue*>(old), &value);
    }
    luaC_barrierback(lua, obj2gco(row), &value);
}

bool equal(const TValue* a, const TValue* b)
{
    if (ttisfloat(a) && ttisfloat(b)) return fltvalue(a) == fltvalue(b);
    if (ttisinteger(a) && ttisinteger(b)) return ivalue(a) == ivalue(b);
    if (ttisnil(a) || ttisnil(b)) return ttisnil(a) && ttisnil(b);
    return luaV_rawequalobj(a, b);
}

template<lua_Integer Count>
void copyCoordinates(lua_State* lua, Table* dst, Table* src, lua_Integer first)
{
    for (lua_Integer i = first; i < first + Count; ++i)
        set(lua, dst, i, get(src, i));
}

void copyFields(lua_State* lua, Table* dst, Table* src, Field first)
{
    for (unsigned i = first; i < first + 3; ++i) {
        const auto key = static_cast<Field>(i);
        setField(lua, dst, key, field(lua, src, key));
    }
}

int priorSample(lua_State* lua)
{
    lua_settop(lua, 3);
    auto* particles = table(lua, argument(lua, 1));
    auto* prior = table(lua, argument(lua, 2));
    const bool display = !l_isfalse(argument(lua, 3));
    const auto count = static_cast<lua_Integer>(luaH_getn(particles));
    const auto stride = historyWidth(display);
    lua_Integer offset = 0;
    for (lua_Integer i = 1; i <= count; ++i, offset += stride) {
        auto* particle = rowAt(lua, particles, i);
        for (lua_Integer n = 1; n <= 3; ++n) {
            set(lua, prior, offset + n, get(particle, n));
            if (display) {
                set(lua, prior, offset + 3 + n, field(lua, particle, static_cast<Field>(RequestX + n - 1)));
            } else {
                set(lua, prior, offset + 3 + n, get(particle, 6 + n));
                set(lua, prior, offset + 6 + n, field(lua, particle, static_cast<Field>(Vx + n - 1)));
            }
        }
    }
    return 0;
}

bool sameRows(lua_State* lua)
{
    auto* particles = table(lua, argument(lua, 1));
    auto* peers = table(lua, argument(lua, 2));
    auto* targets = table(lua, argument(lua, 3));
    auto* frames = table(lua, argument(lua, 4));
    auto* over = l_isfalse(argument(lua, 5)) ? nullptr : table(lua, argument(lua, 5));
    auto* prior = l_isfalse(argument(lua, 6)) ? nullptr : table(lua, argument(lua, 6));
    const bool display = !l_isfalse(argument(lua, 7));
    const auto count = static_cast<lua_Integer>(luaH_getn(particles));
    const auto stride = historyWidth(display);
    lua_Integer offset = 0;
    for (lua_Integer i = 1; i <= count; ++i, offset += stride) {
        auto* particle = rowAt(lua, particles, i);
        auto* peer = rowAt(lua, peers, i);
        if (prior) {
            for (lua_Integer n = 1; n <= 3; ++n) {
                if (!equal(get(particle, n), get(prior, offset + n))) return false;
                if (display) {
                    if (!equal(field(lua, particle, static_cast<Field>(RequestX + n - 1)),
                               get(prior, offset + 3 + n))) return false;
                } else {
                    if (!equal(get(particle, 6 + n), get(prior, offset + 3 + n)) ||
                        !equal(field(lua, particle, static_cast<Field>(Vx + n - 1)),
                               get(prior, offset + 6 + n))) return false;
                }
            }
        }
        const auto id = node(lua, particle);
        const auto* target = get(targets, id);
        const auto* frame = get(frames, node(lua, peer));
        if (!equal(target, frame)) {
            auto* a = table(lua, target);
            auto* b = table(lua, frame);
            for (lua_Integer n = 1; n <= 7; ++n)
                if (!equal(get(a, n), get(b, n))) return false;
        }
        if (display) {
            if (!over) luaL_error(lua, "IASPal display history expected an override table");
            const auto* override = get(over, id);
            auto* request = table(lua, l_isfalse(override) ? target : override);
            for (lua_Integer n = 1; n <= 3; ++n)
                if (!equal(get(request, n), field(lua, peer, static_cast<Field>(RequestX + n - 1)))) return false;
        }
    }
    return true;
}

int sameFrames(lua_State* lua)
{
    lua_settop(lua, 7);
    lua_pushboolean(lua, sameRows(lua));
    return 1;
}

int adoptComponent(lua_State* lua)
{
    lua_settop(lua, 6);
    auto* particles = table(lua, argument(lua, 1));
    auto* peers = table(lua, argument(lua, 2));
    auto* writable = table(lua, argument(lua, 3));
    auto* over = l_isfalse(argument(lua, 4)) ? nullptr : table(lua, argument(lua, 4));
    auto* outputs = l_isfalse(argument(lua, 5)) ? nullptr : table(lua, argument(lua, 5));
    const bool display = !l_isfalse(argument(lua, 6));
    const auto count = static_cast<lua_Integer>(luaH_getn(particles));
    for (lua_Integer i = 1; i <= count; ++i) {
        auto* particle = rowAt(lua, particles, i);
        auto* peer = rowAt(lua, peers, i);
        copyCoordinates<3>(lua, particle, peer, 1);
        copyFields(lua, particle, peer, display ? RequestX : Vx);
        if (!display) copyCoordinates<3>(lua, particle, peer, 7);
        if (over && outputs && !l_isfalse(get(writable, i))) {
            auto* dst = rowAt(lua, over, node(lua, particle));
            auto* src = rowAt(lua, outputs, node(lua, peer));
            copyCoordinates<7>(lua, dst, src, 1);
        }
    }
    return 0;
}

int saveComponent(lua_State* lua)
{
    lua_settop(lua, 6);
    auto* particles = table(lua, argument(lua, 1));
    auto* targets = table(lua, argument(lua, 2));
    auto* outputs = l_isfalse(argument(lua, 3)) ? nullptr : table(lua, argument(lua, 3));
    auto* savedParticles = table(lua, argument(lua, 4));
    auto* savedTargets = table(lua, argument(lua, 5));
    auto* savedOutputs = table(lua, argument(lua, 6));
    const auto count = static_cast<lua_Integer>(luaH_getn(particles));
    for (lua_Integer i = 1; i <= count; ++i) {
        auto* particle = rowAt(lua, particles, i);
        auto* saved = rowAt(lua, savedParticles, i);
        copyCoordinates<3>(lua, saved, particle, 1);
        copyCoordinates<3>(lua, saved, particle, 7);
        copyFields(lua, saved, particle, Vx);
        const auto id = node(lua, particle);
        auto* target = rowAt(lua, savedTargets, id);
        auto* src = rowAt(lua, targets, id);
        copyCoordinates<7>(lua, target, src, 1);
        if (outputs) {
            const auto* row = get(outputs, id);
            if (!l_isfalse(row)) {
                auto* dst = rowAt(lua, savedOutputs, id);
                auto* src = table(lua, row);
                copyCoordinates<7>(lua, dst, src, 1);
            }
        }
    }
    return 0;
}

} // namespace

void installComponentKernels(lua_State* lua)
{
    static constexpr luaL_Reg methods[] = {
        {"priorSample", priorSample}, {"sameFrames", sameFrames},
        {"adoptComponent", adoptComponent}, {"saveComponent", saveComponent}
    };
    lua_createtable(lua, 0, static_cast<int>(std::size(methods)));
    for (const auto& method : methods) {
        for (const auto* key : keys) lua_pushstring(lua, key);
        lua_pushcclosure(lua, method.func, static_cast<int>(keys.size()));
        lua_setfield(lua, -2, method.name);
    }
    lua_setglobal(lua, "IASPalComponentKernels");
}

} // namespace ias::game
