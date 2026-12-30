#include "interpolation_kernels.hpp"

#include <cmath>

extern "C" {
#include <lauxlib.h>
#include <lua.h>

// These kernels execute only in IASPal's private, statically linked Lua 5.4.7
// state. Access its pose tables without the push/get/pop overhead per number.
#include <lgc.h>
#include <lobject.h>
#include <lstate.h>
#include <ltable.h>
#include <lvm.h>
}

static_assert(LUA_VERSION_RELEASE_NUM == 50407);

namespace ias::game {
namespace {

const TValue* argument(lua_State* lua, int index)
{
    return s2v(lua->ci->func.p + index);
}

Table* table(lua_State* lua, const TValue* value)
{
    if (!ttistable(value))
        luaL_error(lua, "IASPal interpolation expected a pose table");
    return hvalue(value);
}

const TValue* coordinate(Table* row, unsigned index)
{
    // Dense pose rows normally hold all seven values in their array part.
    return index <= row->alimit ? row->array + index - 1 : luaH_getint(row, index);
}

lua_Number real(lua_State* lua, const TValue* value)
{
    if (!ttisnumber(value))
        luaL_error(lua, "IASPal interpolation expected a numeric pose value");
    return nvalue(value);
}

void putValue(lua_State* lua, Table* row, unsigned index, TValue* value)
{
    if (index <= row->alimit) {
        setobj2t(lua, row->array + index - 1, value);
    } else {
        luaH_setint(lua, row, index, value);
    }
}

void put(lua_State* lua, Table* row, unsigned index, lua_Number value)
{
    TValue number;
    setfltvalue(&number, value);
    putValue(lua, row, index, &number);
}

struct Phase {
    lua_Number value;
    bool integer;
    lua_Integer exact;
};

Phase phaseAt(lua_State* lua, int index)
{
    const auto* value = argument(lua, index);
    return {real(lua, value), bool(ttisinteger(value)), ttisinteger(value) ? ivalue(value) : 0};
}

lua_Number lerp(lua_State* lua, const TValue* a, const TValue* b, lua_Number phase)
{
    const auto start = real(lua, a);
    const auto end = real(lua, b);
    // Subtraction between integer Lua values happens before conversion to
    // a float by the fractional phase.
    const lua_Number delta = ttisinteger(a) && ttisinteger(b)
        ? static_cast<lua_Number>(intop(-, ivalue(b), ivalue(a)))
        : end - start;
    return start + phase * delta;
}

lua_Integer integerDot(const TValue* const* a, const TValue* const* b)
{
    lua_Integer dot = 0;
    for (int i = 0; i < 4; ++i)
        dot = intop(+, dot, intop(*, ivalue(a[i]), ivalue(b[i])));
    return dot;
}

void blend(lua_State* lua, Table* dst, Table* previous, Table* current, Phase phase)
{
    // All three positions are read before assignment. Existing destination
    // rows may alias either endpoint and position-only samples keep [5..7].
    TValue position[3];
    for (unsigned i = 0; i < 3; ++i) {
        const auto* a = coordinate(previous, i + 1);
        const auto* b = coordinate(current, i + 1);
        if (phase.integer && ttisinteger(a) && ttisinteger(b)) {
            setivalue(position + i, intop(+, ivalue(a), intop(*, phase.exact, intop(-, ivalue(b), ivalue(a)))));
        } else {
            setfltvalue(position + i, lerp(lua, a, b, phase.value));
        }
    }
    for (unsigned i = 0; i < 3; ++i)
        putValue(lua, dst, i + 1, position + i);

    const auto* rotation = coordinate(current, 4);
    if (l_isfalse(rotation)) {
        TValue nil;
        setnilvalue(&nil);
        luaH_setint(lua, dst, 4, &nil);
        return;
    }

    const TValue* a[4];
    const TValue* b[4];
    lua_Number q[4], r[4];
    bool integerRotation = true;
    for (unsigned i = 0; i < 4; ++i) {
        a[i] = coordinate(previous, i + 4);
        b[i] = coordinate(current, i + 4);
        q[i] = real(lua, a[i]);
        r[i] = real(lua, b[i]);
        integerRotation = integerRotation && ttisinteger(a[i]) && ttisinteger(b[i]);
    }
    const bool flip = integerRotation ? integerDot(a, b) < 0
        : q[0] * r[0] + q[1] * r[1] + q[2] * r[2] + q[3] * r[3] < 0;
    if (integerRotation && phase.integer) {
        lua_Integer rotation[4];
        lua_Integer squared = 0;
        for (unsigned i = 0; i < 4; ++i) {
            const auto end = flip ? intop(-, 0, ivalue(b[i])) : ivalue(b[i]);
            rotation[i] = intop(+, ivalue(a[i]), intop(*, phase.exact, intop(-, end, ivalue(a[i]))));
            squared = intop(+, squared, intop(*, rotation[i], rotation[i]));
        }
        const auto inverse = 1 / std::sqrt(static_cast<lua_Number>(squared));
        for (unsigned i = 0; i < 4; ++i)
            put(lua, dst, i + 4, static_cast<lua_Number>(rotation[i]) * inverse);
        return;
    }
    for (unsigned i = 0; i < 4; ++i) {
        const auto end = flip ? -r[i] : r[i];
        const auto delta = ttisinteger(a[i]) && ttisinteger(b[i])
            ? static_cast<lua_Number>(intop(-, flip ? intop(-, 0, ivalue(b[i])) : ivalue(b[i]), ivalue(a[i])))
            : end - q[i];
        q[i] += phase.value * delta;
    }
    const auto inverse = 1 / std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    for (unsigned i = 0; i < 4; ++i)
        put(lua, dst, i + 4, q[i] * inverse);
}

void putVersion(lua_State* lua, Table* row, TString* key, TValue* revision)
{
    const auto* slot = luaH_getshortstr(row, key);
    if (!isabstkey(slot)) {
        setobj2t(lua, const_cast<TValue*>(slot), revision);
        return;
    }
    TValue field;
    setsvalue(lua, &field, key);
    luaH_finishset(lua, row, &field, slot, revision);
    luaC_barrierback(lua, obj2gco(row), &field);
}

void writeBlend(lua_State* lua, lua_Integer id, Table* previous, Table* current,
                const TValue* existing, TString* key, TValue* revision, Phase phase)
{
    const bool fresh = l_isfalse(existing);
    Table* dst;
    if (fresh) {
        lua_createtable(lua, 7, 1);
        dst = hvalue(s2v(lua->top.p - 1));
    } else {
        dst = table(lua, existing);
    }
    blend(lua, dst, previous, current, phase);
    putVersion(lua, dst, key, revision);
    if (fresh)
        lua_rawseti(lua, 5, id);
}

bool equalRevision(const TValue* a, const TValue* b)
{
    if (ttisinteger(a) && ttisinteger(b))
        return ivalue(a) == ivalue(b);
    return luaV_rawequalobj(a, b);
}

lua_Integer boneId(lua_State* lua, Table* group, lua_Integer index)
{
    const auto* value = luaH_getint(group, index);
    if (ttisinteger(value))
        return ivalue(value);
    lua_Integer id{};
    // JSON and native adapters may represent integral IDs as Lua floats.
    // Lua tables canonicalize such numeric keys to the corresponding integer.
    if (!ttisfloat(value) || !luaV_flttointeger(fltvalue(value), &id, F2Ieq))
        luaL_error(lua, "IASPal interpolation expected an integral bone ID");
    return id;
}

int interpolateInput(lua_State* lua)
{
    lua_settop(lua, 5);
    auto* groups = table(lua, argument(lua, 1));
    auto* previous = table(lua, argument(lua, 2));
    auto* current = table(lua, argument(lua, 3));
    const auto phase = phaseAt(lua, 4);
    auto* out = table(lua, argument(lua, 5));
    auto* key = tsvalue(&clCvalue(s2v(lua->ci->func.p))->upvalue[0]);

    for (lua_Integer index = 1;; ++index) {
        const auto* groupValue = luaH_getint(groups, index);
        if (ttisnil(groupValue)) break;
        auto* group = table(lua, groupValue);
        const auto head = boneId(lua, group, 1);
        auto* old = table(lua, luaH_getint(previous, head));
        auto* row = table(lua, luaH_getint(current, head));
        const auto* dst = luaH_getint(out, head);
        const auto* version = luaH_getshortstr(row, key);
        TValue revision;
        if (equalRevision(luaH_getshortstr(old, key), version)) {
            if (ttisinteger(version)) {
                setivalue(&revision, intop(-, 0, ivalue(version)));
            } else {
                setfltvalue(&revision, -real(lua, version));
            }
            if (ttistable(dst) && equalRevision(luaH_getshortstr(hvalue(dst), key), &revision))
                continue;
        } else {
            setbfvalue(&revision);
        }

        writeBlend(lua, head, old, row, dst, key, &revision, phase);
        const auto count = static_cast<lua_Integer>(luaH_getn(group));
        for (lua_Integer i = 2; i <= count; ++i) {
            const auto id = boneId(lua, group, i);
            writeBlend(lua, id, table(lua, luaH_getint(previous, id)),
                table(lua, luaH_getint(current, id)), luaH_getint(out, id), key, &revision, phase);
        }
    }
    return 1;
}

int blendPose(lua_State* lua)
{
    lua_settop(lua, 4);
    const auto phase = phaseAt(lua, 4);
    blend(lua, table(lua, argument(lua, 1)), table(lua, argument(lua, 2)),
               table(lua, argument(lua, 3)), phase);
    lua_settop(lua, 1);
    return 1;
}

} // namespace

void installInterpolationKernels(lua_State* lua)
{
    lua_createtable(lua, 0, 2);
    lua_pushliteral(lua, "version");
    lua_pushcclosure(lua, interpolateInput, 1);
    lua_setfield(lua, -2, "interpolateInput");
    lua_pushcfunction(lua, blendPose);
    lua_setfield(lua, -2, "blendPose");
    lua_setglobal(lua, "IASPalInterpolationKernels");
}

} // namespace ias::game
