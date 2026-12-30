// The loader supplies a validated IAS definition and flat numeric rows. No
// engine objects or references to per-frame Lua memory survive these calls.
#include "solver.h"
#include <cmath>
#include <cstring>
#include <stdexcept>
extern "C" {
#include <lauxlib.h>
#include <lua.h>
}
namespace {
using namespace ias;
constexpr const char *tag = "IASPal.Physics.1";
struct Handle {
    Solver *solver;
};
void require(bool ok, const char *what) {
    if (!ok)
        throw std::invalid_argument(what);
}

// Binding happens once per active profile. Read only data fields, never
// callbacks or metatable properties. All ids are checked before use.
struct Table {
    lua_State *L;
    int index;
    Table(lua_State *state, int i) : L(state), index(lua_absindex(L, i)) {
        require(lua_istable(L, index), "expected table");
    }
    void push(int k) const { lua_rawgeti(L, index, k); }
    void push(const char *key) const {
        lua_pushstring(L, key);
        lua_rawget(L, index);
    }
    template <class K> Table sub(K k) const {
        push(k);
        return {L, -1};
    }
    void pop() const { lua_settop(L, index - 1); }
    template <class K> bool flag(K k) const {
        push(k);
        bool v = lua_toboolean(L, -1);
        lua_pop(L, 1);
        return v;
    }
    template <class K> double num(K k, double fallback = NAN) const {
        push(k);
        double n = lua_type(L, -1) == LUA_TNUMBER ? lua_tonumber(L, -1) : lua_isnil(L, -1) ? fallback : NAN;
        lua_pop(L, 1);
        require(std::isfinite(n), "expected finite value");
        return n;
    }
    template <class K> Id id(K k, Id bound, Id lower = 1) const {
        double x = num(k);
        require(x >= lower && x <= bound && x == std::floor(x), "index out of range");
        return static_cast<Id>(x);
    }
    Id size(Id limit = 65536) const {
        size_t n = lua_rawlen(L, index);
        require(n <= limit, "array too large");
        return static_cast<Id>(n);
    }
    Vec vec(int i = 1) const { return {num(i), num(i + 1), num(i + 2)}; }
    Quat quat() const { return {num(1), num(2), num(3), num(4)}; }
    template <class F> void each(F fn) const {
        const Id n = size();
        for (Id i = 1; i <= n; ++i) {
            auto item = sub(i);
            fn(item);
            item.pop();
        }
    }
};
void parseRule(Table r, Rule &rule, Id count, bool v2) {
    auto inputs = r.sub("inputs");
    require(inputs.size(2) > 0, "no rule input");
    inputs.each([&](Table v) {
        auto q = v.sub(3);
        rule.inputs.push_back({v.id(1, count), v.id(2, count), q.quat()});
        q.pop();
    });
    inputs.pop();
    rule.influence = r.num("influence", 1);
    rule.mode = r.flag("mode") ? r.id("mode", 3, 0) : 0;
    auto axes = r.sub("axes");
    require(axes.size() == 3, "invalid curve axes");
    for (int i = 0; i < 3; ++i) {
        auto a = axes.sub(i + 1);
        auto &curve = rule.curves[i];
        curve.first = a.num(1);
        curve.second = rule.inputs.size() == 2 ? a.num(2) : 1;
        curve.axis = rule.inputs.size() == 2 ? a.id(3, 3) - 1 : 0;
        curve.kind = v2 && a.flag(5) ? a.id(5, 4, 0) : 0;
        auto points = a.sub(4);
        require(points.size() > 0, "empty curve");
        points.each([&](Table knot) {
            double x = knot.num(1);
            require(curve.knots.empty() || x > curve.knots.back().angle, "unsorted curve");
            curve.knots.push_back({x, knot.vec(2), {}});
        });
        points.pop();
        if (curve.kind == 2 || curve.kind == 3) {
            auto slopes = a.sub(6);
            require(slopes.size() == curve.knots.size(), "missing tangents");
            size_t k = 0;
            slopes.each([&](Table p) { curve.knots[k++].tangent = p.vec(); });
            slopes.pop();
        }
        a.pop();
    }
    axes.pop();
}
void parseJoint(Table v, Joint &j, Id count, Id columns) {
    auto ids = v.sub(1);
    require(ids.size() == 1, "multiple joint owners");
    j.node = ids.id(1, count);
    ids.pop();
    j.stiffness = v.num(2);
    j.damping = v.num(3);
    j.cosine = v.num(4);
    j.sine = v.num(5);
    j.radius = v.num(6);
    if (v.flag(7)) {
        auto cs = v.sub(7);
        const auto n = cs.size();
        for (Id i = 1; i <= n; ++i)
            j.contacts.push_back(cs.id(i, columns) - 1);
        cs.pop();
    }
    j.hasDirection = v.flag(8);
    if (j.hasDirection)
        j.direction = v.vec(8);
    if (v.flag(11)) {
        v.push(11);
        const char *kind = lua_tostring(v.L, -1);
        require(kind, "invalid joint limit");
        j.limit = std::strcmp(kind, "HINGE") == 0 ? Limit::Hinge : Limit::Ellipse;
        lua_pop(v.L, 1);
        j.axis = v.vec(14);
        j.angleX = v.num(12);
        require(j.angleX >= 0, "negative hinge angle");
        if (j.limit == Limit::Ellipse)
            j.angleY = v.num(13);
    }
}
void parse(Table def, Solver &s, Id count) {
    s.fixed = def.num("fixed_dt", 1. / 60);
    require(s.fixed >= 1. / 240 - 1.e-9 && s.fixed <= 1. / 15 + 1.e-8, "invalid fixed step");
    auto sources = def.sub("sources");
    auto n = sources.size();
    for (Id i = 1; i <= n; ++i)
        s.sources.push_back(sources.id(i, count));
    sources.pop();
    auto rules = def.sub("rules");
    bool v2 = def.flag("poseVersion");
    rules.each([&](Table row) {
        require(!v2 || !row.flag("physical"), "guided rule");
        parseRule(row, s.rules.emplace_back(), count, v2);
    });
    rules.pop();
    auto bones = def.sub("localBones");
    require(bones.size(count) > 0, "empty skeleton");
    bones.each([&](Table v) {
        auto p = v.sub(3), q = v.sub(4);
        auto &b = s.bones.emplace_back();
        b.id = v.id(1, count);
        b.parent = v.id(2, count);
        b.rest = {p.vec(), q.quat()};
        if (v.flag(5))
            b.rule = v.id(5, static_cast<Id>(s.rules.size()));
        b.passive = v.flag(7);
        p.pop();
    });
    bones.pop();
    auto cols = def.sub("cols");
    cols.each([&](Table v) {
        auto &c = s.cols.emplace_back();
        c.first = v.id(1, count);
        c.second = v.id(2, count);
        c.a = v.vec(3);
        c.b = v.vec(6);
        c.radius = v.num(9);
        c.type = v.id(10, 2, 0);
        c.inside = v.flag(11);
        require(c.type != 2 || c.b.squared() >= 1.e-14, "zero plane normal");
    });
    cols.pop();
    auto chains = def.sub("chains");
    chains.each([&](Table v) {
        require(v.num("segment_count", 0) == 0, "swept segment");
        auto &ch = s.chains.emplace_back();
        ch.swing = v.flag("root_swing");
        ch.bend = v.flag("bend");
        if (v.flag("attach"))
            ch.attach = v.id("attach", count);
        auto force = v.sub("force");
        ch.force = force.vec();
        force.pop();
        auto js = v.sub("j");
        require(js.size() >= 2, "short chain");
        js.each(
            [&](Table j) { parseJoint(j, ch.joints.emplace_back(), count, static_cast<Id>(s.cols.size())); });
        js.pop();
    });
    chains.pop();
    require(!s.chains.empty() || !s.rules.empty(), "empty profile");
    s.prepare();
}
int release(lua_State *L) {
    auto *h = static_cast<Handle *>(luaL_checkudata(L, 1, tag));
    delete h->solver;
    h->solver = nullptr;
    return 0;
}
int bind(lua_State *L) {
    lua_settop(L, 1);
    luaL_checkstack(L, 24, "IAS profile");
    auto *h = static_cast<Handle *>(lua_newuserdatauv(L, sizeof(Handle), 0));
    h->solver = nullptr;
    luaL_setmetatable(L, tag);
    try {
        Table def(L, 1);
        // The reference binder decides when a pose driver needs the live
        // garment schedule. Never simulate just half of a coupled profile.
        require(!def.flag("links") && !def.flag("dynamic") && !def.flag("contactSolver"),
                "coupled or swept profile");
        Id count = def.id("count", 65536);
        h->solver = new Solver(count);
        parse(def, *h->solver, count);
        return 1;
    } catch (const std::exception &e) {
        delete h->solver;
        h->solver = nullptr;
        lua_pushnil(L);
        lua_pushstring(L, e.what());
        return 2;
    }
}
double scalar(lua_State *L, int k) {
    if (lua_rawgeti(L, -1, k) != LUA_TNUMBER)
        luaL_error(L, "expected numeric input");
    double x = lua_tonumber(L, -1);
    lua_pop(L, 1);
    if (!std::isfinite(x))
        luaL_error(L, "nonfinite pose input");
    return x;
}
int step(lua_State *L) {
    auto *h = static_cast<Handle *>(luaL_checkudata(L, 1, tag));
    if (!h->solver)
        return luaL_error(L, "closed IAS solver");
    auto &s = *h->solver;
    luaL_checktype(L, 2, LUA_TTABLE);
    luaL_checktype(L, 3, LUA_TTABLE);
    const auto dt = luaL_checknumber(L, 4);
    if (!(dt >= 0 && std::isfinite(dt)))
        return luaL_error(L, "invalid frame time");
    for (auto id : s.read) {
        if (lua_rawgeti(L, 2, id) != LUA_TTABLE)
            return luaL_error(L, "missing input bone %d", int(id));
        s.input[id] = {{scalar(L, 1), scalar(L, 2), scalar(L, 3)},
                       {scalar(L, 4), scalar(L, 5), scalar(L, 6), scalar(L, 7)}};
        lua_pop(L, 1);
    }
    auto status = s.step(dt, lua_toboolean(L, 5));
    for (auto &b : s.bones) {
        auto &p = s.output[b.id];
        if (lua_rawgeti(L, 3, b.id) != LUA_TTABLE) {
            lua_pop(L, 1);
            lua_createtable(L, 7, 0);
            lua_pushvalue(L, -1);
            lua_rawseti(L, 3, b.id);
        }
        int k = 0;
        for (double x : {p.p.x, p.p.y, p.p.z, p.q.x, p.q.y, p.q.z, p.q.w}) {
            if (!std::isfinite(x))
                return luaL_error(L, "nonfinite solver output");
            lua_pushnumber(L, x);
            lua_rawseti(L, -2, ++k);
        }
        lua_pop(L, 1);
    }
    lua_pushinteger(L, status.ticks);
    lua_pushboolean(L, status.reset);
    return 2;
}
} // namespace
#ifdef _WIN32
#define IAS_EXPORT __declspec(dllexport)
#else
#define IAS_EXPORT __attribute__((visibility("default")))
#endif
extern "C" IAS_EXPORT int luaopen_ias_physics(lua_State *L) {
    luaL_newmetatable(L, tag);
    lua_pushcfunction(L, release);
    lua_setfield(L, -2, "__gc");
    lua_pop(L, 1);
    const luaL_Reg api[] = {{"bind", bind}, {"step", step}, {nullptr, nullptr}};
    luaL_newlib(L, api);
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "abi");
    return 1;
}
