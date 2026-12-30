#include "physics.hpp"
#include "anchor_kernels.hpp"
#include "bar_kernels.hpp"
#include "broadphase_kernels.hpp"
#include "chain_kernels.hpp"
#include "clock_kernels.hpp"
#include "component_kernels.hpp"
#include "contact_clock_host.hpp"
#include "contact_kernels.hpp"
#include "direct_host.hpp"
#include "garment_kernels.hpp"
#include "host_kernels.hpp"
#include "interpolation_kernels.hpp"
#include "link_kernels.hpp"
#include "sampling_kernels.hpp"
#include "strip_frame_kernels.hpp"
#include "strip_kernels.hpp"
#include "tail_kernels.hpp"
#include "../lua_points.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <functional>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
}

namespace ias::game {
namespace {
using Json = nlohmann::json;
constexpr auto absent = std::numeric_limits<std::size_t>::max();

void require(bool ok, const char *message) {
    if (!ok)
        throw std::invalid_argument(message);
}
const Json &array(const Json &v) {
    require(v.is_array() && v.size() <= 65536, "invalid physics array");
    return v;
}

const Json &item(const Json &row, std::size_t i) {
    require(row.is_array(), "expected a physics array");
    return row.at(i);
}
bool flag(const Json &obj, const char *key) {
    const auto found = obj.find(key);
    return found != obj.end() && !found->is_null() && (!found->is_boolean() || found->get<bool>());
}
Id index(const Json &v, std::size_t limit, Id min = 1) {
    require(v.is_number(), "expected numeric physics index");
    const auto x = v.get<double>();
    require(x >= min && x <= limit && x == std::floor(x), "physics index out of range");
    return static_cast<Id>(x);
}

bool finite(const Pose &p) {
    const auto &q = p.q;
    return std::isfinite(p.p.squared()) && std::isfinite(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
}

Quat normalized(Quat q) {
    const auto n = std::sqrt(q.x*q.x + q.y*q.y + q.z*q.z + q.w*q.w);
    return n < 1.e-8 ? Quat{} : Quat{q.x/n, q.y/n, q.z/n, q.w/n};
}

// Scale the shortest rotation from the animated pose to the solved pose.
Quat scaleRotation(Quat animated, Quat solved, double amplitude) {
    const auto delta = solved * animated.inverse();
    const Vec axis{delta.x, delta.y, delta.z};
    const double length = std::sqrt(axis.squared());
    if (length < 1.e-12)
        return animated;
    const double halfAngle = std::atan2(length, std::abs(delta.w)) * amplitude;
    const double scale = (delta.w < 0 ? -1 : 1) * std::sin(halfAngle) / length;
    return normalized(Quat{axis.x * scale, axis.y * scale, axis.z * scale, std::cos(halfAngle)} * animated);
}

constexpr std::string_view referenceChunks[] = {
#include "ias_solver_chunks.inc"
};

class Stack {
  public:
    explicit Stack(lua_State *lua) : lua_(lua), top_(lua_gettop(lua)) {}
    ~Stack() { lua_settop(lua_, top_); }
  private:
    lua_State *lua_;
    int top_;
};

void pushJson(lua_State *lua, const Json &value, unsigned depth = 0) {
    require(depth < 48 && lua_checkstack(lua, 4), "physics descriptor nesting too deep");
    if (value.is_array()) {
        lua_createtable(lua, static_cast<int>(value.size()), 0);
        int i = 1;
        for (const auto &child : value) {
            pushJson(lua, child, depth + 1);
            lua_rawseti(lua, -2, i++);
        }
    } else if (value.is_object()) {
        lua_createtable(lua, 0, static_cast<int>(value.size()));
        for (const auto &[key, child] : value.items()) {
            lua_pushlstring(lua, key.data(), key.size());
            pushJson(lua, child, depth + 1);
            lua_rawset(lua, -3);
        }
    } else if (value.is_boolean()) {
        lua_pushboolean(lua, value.get<bool>());
    } else if (value.is_number_integer() && !value.is_number_unsigned()) {
        lua_pushinteger(lua, value.get<lua_Integer>());
    } else if (value.is_number()) {
        lua_pushnumber(lua, value.get<double>());
    } else if (value.is_string()) {
        const auto &str = value.get_ref<const std::string &>();
        lua_pushlstring(lua, str.data(), str.size());
    } else {
        lua_pushnil(lua);
    }
}

void checkLua(lua_State *lua, int status) {
    if (status == LUA_OK)
        return;
    const auto *message = lua_tostring(lua, -1);
    throw std::runtime_error(message ? message : "IAS 2.2.1 solver error");
}

void pushPose(lua_State *lua, const Pose &pose) {
    int i = 1;
    for (auto x : {pose.p.x, pose.p.y, pose.p.z, pose.q.x, pose.q.y, pose.q.z, pose.q.w}) {
        lua_pushnumber(lua, x);
        lua_rawseti(lua, -2, i++);
    }
}

bool fieldFlag(lua_State *lua, int table, const char *name) {
    lua_getfield(lua, table, name);
    const bool result = lua_toboolean(lua, -1);
    lua_pop(lua, 1);
    return result;
}

bool fieldNonEmpty(lua_State *lua, int table, const char *name) {
    lua_getfield(lua, table, name);
    const bool result = lua_istable(lua, -1) && lua_rawlen(lua, -1) != 0;
    lua_pop(lua, 1);
    return result;
}

unsigned fieldInteger(lua_State *lua, int table, const char *name) {
    lua_getfield(lua, table, name);
    const auto result = static_cast<unsigned>(lua_tointeger(lua, -1));
    lua_pop(lua, 1);
    return result;
}

} // namespace

struct PhysicsState::Reference {
    std::unique_ptr<lua_State, decltype(&lua_close)> state{luaL_newstate(), lua_close};
    lua_State *lua = state.get();
    int bind = LUA_NOREF;
    std::map<std::string, int> sharedKeys;
    unsigned linked = 0;

    Reference() {
        if (!lua)
            throw std::bad_alloc();
        // Load only the trusted bundled module. Descriptors enter as tables.
        luaL_requiref(lua, "_G", luaopen_base, 1);
        lua_pop(lua, 1);
        luaL_requiref(lua, LUA_MATHLIBNAME, luaopen_math, 1);
        lua_pop(lua, 1);
        luaL_requiref(lua, LUA_TABLIBNAME, luaopen_table, 1);
        lua_pop(lua, 1);
        luaL_requiref(lua, LUA_STRLIBNAME, luaopen_string, 1);
        lua_pop(lua, 1);
        installAnchorKernels(lua);
        installBarKernels(lua);
        installBroadphaseKernels(lua);
        installChainKernels(lua);
        installClockKernels(lua);
        installComponentKernels(lua);
        installContactClockHost(lua);
        installContactKernels(lua);
        installDirectHost(lua);
        installGarmentKernels(lua);
        installHostKernels(lua);
        installInterpolationKernels(lua);
        installLinkKernels(lua);
        installSamplingKernels(lua);
        installStripFrameKernels(lua);
        installStripKernels(lua);
        installTailKernels(lua);
        lua_pushnil(lua);
        lua_setglobal(lua, "dofile");
        lua_pushnil(lua);
        lua_setglobal(lua, "loadfile");
        lua_pushnil(lua);
        lua_setglobal(lua, "load");
        auto chunk = referenceChunks;
        checkLua(lua, lua_load(lua, [](lua_State *, void *context, std::size_t *size) -> const char * {
            auto &next = *static_cast<const std::string_view **>(context);
            if (next == std::end(referenceChunks)) {
                *size = 0;
                return nullptr;
            }
            *size = next->size();
            return (next++)->data();
        }, &chunk, "@ias_solver.lua", "t"));
        checkLua(lua, lua_pcall(lua, 0, 1, 0));
        lua_getfield(lua, -1, "bindProfile");
        bind = luaL_ref(lua, LUA_REGISTRYINDEX);
        lua_pop(lua, 1);
    }

    int scope() const {
        const bool paired = std::any_of(sharedKeys.begin(), sharedKeys.end(),
                                        [](const auto &key) { return key.second > 1; });
        if (linked < 2 && !paired)
            return 0;
        lua_createtable(lua, 0, static_cast<int>(sharedKeys.size()) + 2);
        for (const auto &[key, count] : sharedKeys) {
            lua_pushboolean(lua, count > 1);
            lua_setfield(lua, -2, key.c_str());
        }
        lua_pushboolean(lua, paired);
        lua_setfield(lua, -2, "paired");
        lua_pushboolean(lua, linked > 1);
        lua_setfield(lua, -2, "components");
        return lua_gettop(lua);
    }
};

struct PhysicsState::Profile {
    lua_State *lua = nullptr;
    int state = LUA_NOREF;
    Json definition;
    std::string variant;
    std::unique_ptr<Solver> points;
    HostFrame *nativeFrame = nullptr;
    std::vector<std::string> shareKeys;
    std::vector<std::size_t> ids;
    std::vector<Id> reads, writes;
    Poses output;
    unsigned resets = 0;
    bool linked = false, shareable = false, restart = true;
    int luaDefinition = LUA_NOREF;

    ~Profile() {
        if (lua)
            luaL_unref(lua, LUA_REGISTRYINDEX, state);
        if (lua && luaDefinition != LUA_NOREF)
            luaL_unref(lua, LUA_REGISTRYINDEX, luaDefinition);
    }

    void bind(const Reference &reference, const Json &def, const Json &parents,
              const std::vector<std::string> &boneNames) {
        lua = reference.lua;
        Stack stack(lua);
        lua_rawgeti(lua, LUA_REGISTRYINDEX, reference.bind);
        pushJson(lua, def);
        lua_pushvalue(lua, -1);
        luaDefinition = luaL_ref(lua, LUA_REGISTRYINDEX);
        lua_createtable(lua, 0, static_cast<int>(reads.size()));
        for (auto id : reads) {
            lua_createtable(lua, 7, 0);
            pushPose(lua, {});
            lua_rawseti(lua, -2, id);
        }
        lua_createtable(lua, 0, static_cast<int>(reads.size()));
        for (auto id : reads) {
            if (boneNames.empty())
                break;
            lua_pushinteger(lua, id);
            lua_setfield(lua, -2, boneNames[ids[id]].c_str());
        }
        const auto &name = variant.empty() ? std::string("avatar") : variant;
        lua_pushlstring(lua, name.data(), name.size());
        pushJson(lua, parents);
        pushJson(lua, def.value("resourceVersion", Json()));
        checkLua(lua, lua_pcall(lua, 6, 1, 0));

        const auto ref = lua_gettop(lua);
        nativeFrame = hostFrame(lua, ref);
        lua_getfield(lua, ref, "root");
        const auto root = lua_gettop(lua);
        lua_rawgeti(lua, LUA_REGISTRYINDEX, luaDefinition);
        const auto validated = lua_gettop(lua);
        linked = fieldFlag(lua, validated, "links");
        shareable = fieldFlag(lua, validated, "shareable");
        if (!linked && !fieldFlag(lua, validated, "shareable") && !fieldFlag(lua, validated, "dynamic") &&
            !fieldFlag(lua, validated, "contactSolver") && !fieldNonEmpty(lua, validated, "tailRecovery") &&
            !fieldFlag(lua, root, "garment") && !fieldFlag(lua, root, "views")) {
            try {
                points = bindLuaPointSolver(lua, validated);
            } catch (const std::exception &) {
                // Valid IAS profiles outside the point solver keep the
                // reference program and all of its dependencies.
            }
        }
        if (!points && !linked && shareable) {
            // Read the validated definition before releasing both temporary
            // stack values. Share keys determine the per-frame Lua scope.
            lua_getfield(lua, validated, "chains");
            const auto len = lua_rawlen(lua, -1);
            for (std::size_t i = 1; i <= len; ++i) {
                lua_rawgeti(lua, -1, i);
                lua_getfield(lua, -1, "shareKey");
                if (const auto *key = lua_tostring(lua, -1))
                    shareKeys.emplace_back(key);
                lua_pop(lua, 2);
            }
            lua_pop(lua, 1);
        }
        lua_pop(lua, 2);
        state = luaL_ref(lua, LUA_REGISTRYINDEX);
    }

    Result step(const Poses &samples, double dt, bool reset, int scope) {
        if (points) {
            for (auto id : points->read)
                points->input[id] = samples[ids[id]];
            try {
                const auto result = points->step(dt, reset || restart);
                if (std::all_of(writes.begin(), writes.end(), [&](Id id) { return finite(points->output[id]); }))
                    return result;
            } catch (const std::exception &) {
                // Continue with a reset in the reference solver this frame.
            }
            points.reset();
            restart = true;
        }

        Stack stack(lua);
        lua_rawgeti(lua, LUA_REGISTRYINDEX, state);
        const auto current = lua_gettop(lua);
        lua_getfield(lua, current, "u");
        lua_getfield(lua, -1, "input");
        for (auto id : reads) {
            // The bind allocates every input row, and IAS samples those rows
            // into its own history buffers. Refresh the values in place.
            lua_rawgeti(lua, -1, id);
            pushPose(lua, samples[ids[id]]);
            lua_pop(lua, 1);
        }
        lua_pop(lua, 2);
        if (reset || restart) {
            lua_pushnil(lua);
            lua_setfield(lua, current, "previous");
        }
        if (nativeFrame)
            nativeFrame->setInput(samples, ids);
        lua_getfield(lua, current, "step");
        lua_pushvalue(lua, current);
        lua_pushnumber(lua, dt);
        if (scope && (shareable || linked))
            lua_pushvalue(lua, scope);
        else
            lua_pushnil(lua);
        checkLua(lua, lua_pcall(lua, 3, 0, 0));

        if (nativeFrame) {
            for (auto id : writes)
                require(finite(nativeFrame->written[id]), "non-finite IAS pose output");
            const Result result{nativeFrame->ticks, resets != nativeFrame->resets};
            resets = nativeFrame->resets;
            return result;
        }

        const auto resetCount = fieldInteger(lua, current, "resets");
        const Result result{static_cast<int>(fieldInteger(lua, current, "ticks")), resets != resetCount};
        resets = resetCount;
        lua_getfield(lua, current, "written");
        for (auto id : writes) {
            lua_rawgeti(lua, -1, id);
            require(lua_istable(lua, -1), "missing IAS pose output");
            std::array<double, 7> row;
            int i = 1;
            for (auto &x : row) {
                lua_rawgeti(lua, -1, i++);
                int numeric = 0;
                x = lua_tonumberx(lua, -1, &numeric);
                lua_pop(lua, 1);
                require(numeric && std::isfinite(x), "non-finite IAS pose output");
            }
            output[id] = {{row[0], row[1], row[2]}, {row[3], row[4], row[5], row[6]}};
            lua_pop(lua, 1);
        }
        return result;
    }

    const Pose &pose(Id id) const {
        if (points)
            return points->output[id];
        return nativeFrame ? nativeFrame->written[id] : output[id];
    }
};

PhysicsState::PhysicsState() = default;
PhysicsState::~PhysicsState() = default;

void PhysicsState::configure(const Json &definitions, const std::unordered_set<std::string> &activeVariants,
                             std::size_t boneCount, const std::vector<std::string> &boneNames) {
    require(definitions.is_array() && boneCount <= 65536 &&
            (boneNames.empty() || boneNames.size() == boneCount), "invalid physics profiles or skeleton size");
    std::vector<std::unique_ptr<Profile>> next;
    std::vector<PhysicsIssue> issues;
    for (const auto &definition : definitions) {
        std::string variant;
        try {
            const auto fid = definition.find("fid");
            if (fid != definition.end() && !fid->is_null())
                variant = fid->get<std::string>();
            if (!variant.empty() && !activeVariants.count(variant))
                continue;
            auto existing = std::find_if(profiles_.begin(), profiles_.end(), [&](const auto &previous) {
                return previous && previous->definition == definition && frame_.poses.size() == boneCount;
            });
            if (existing != profiles_.end()) {
                next.push_back(std::move(*existing));
                continue;
            }
            const auto &def = definition.at("definition");
            const auto count = index(def.at("count"), 65536);
            if (def.contains("links")) {
                for (const auto &link : array(def.at("links")))
                    require(link.is_array() && link.size() >= 4, "invalid strand link");
            }
            if (def.contains("dynamic")) {
                for (const auto &dynamic : array(def.at("dynamic")))
                    require(dynamic.is_array() && dynamic.size() >= 2, "invalid dynamic collider");
            }
            if (flag(def, "poseVersion")) {
                std::map<Id, std::vector<Id>> dependencies;
                for (const auto &rule : array(def.at("rules"))) {
                    if (!rule.contains("target")) continue;
                    const auto target = index(rule.at("target"), count);
                    for (const auto &driver : array(rule.at("inputs"))) {
                        dependencies[target].push_back(index(item(driver, 0), count));
                        dependencies[target].push_back(index(item(driver, 1), count));
                    }
                }
                std::map<Id, unsigned char> visiting, visited;
                std::function<void(Id)> visit = [&](Id node) {
                    if (visiting[node]) throw std::invalid_argument("cyclic garment driver");
                    if (visited[node]) return;
                    visiting[node] = 1;
                    for (const auto input : dependencies[node]) visit(input);
                    visiting[node] = 0;
                    visited[node] = 1;
                };
                for (const auto &[target, _] : dependencies) visit(target);
            }
            auto profile = std::make_unique<Profile>();
            profile->ids.resize(count + 1, absent);
            for (const auto &pair : array(definition.at("ids"))) {
                const auto local = index(item(pair, 0), count);
                require(profile->ids[local] == absent, "duplicate physics node mapping");
                profile->ids[local] = index(item(pair, 1), boneCount) - 1;
            }
            for (Id id = 1; id <= count; ++id)
                if (profile->ids[id] != absent)
                    profile->reads.push_back(id);
            for (const auto &row : array(def.at("localBones"))) {
                const auto id = index(item(row, 0), count);
                const auto parent = index(item(row, 1), count);
                require(profile->ids[id] != absent && profile->ids[parent] != absent, "missing physics output mapping");
                profile->writes.push_back(id);
            }
            auto checkInput = [&](const Json &id) {
                require(profile->ids[index(id, count)] != absent, "missing physics source mapping");
            };
            for (const auto &id : array(def.at("sources"))) checkInput(id);
            for (const auto &row : array(def.at("rules")))
                for (const auto &driver : array(row.at("inputs"))) {
                    checkInput(item(driver, 0));
                    checkInput(item(driver, 1));
                }
            for (const auto &row : array(def.at("cols"))) {
                checkInput(item(row, 0));
                checkInput(item(row, 1));
            }
            for (const auto &row : array(def.at("chains")))
                for (const auto &joint : array(row.at("j")))
                    for (const auto &id : array(item(joint, 0))) checkInput(id);

            profile->variant = variant;
            profile->definition = definition;
            profile->output.resize(count + 1);
            if (!reference_)
                reference_ = std::make_unique<Reference>();
            profile->bind(*reference_, def, definition.value("parents", Json()), boneNames);
            next.push_back(std::move(profile));
        } catch (const std::exception &e) {
            issues.push_back({variant, e.what()});
        }
    }
    std::stable_sort(next.begin(), next.end(), [](const auto &a, const auto &b) {
        return a->variant < b->variant;
    });
    profiles_ = std::move(next);
    issues_ = std::move(issues);
    sampleIndices_.clear();
    if (reference_) {
        reference_->sharedKeys.clear();
        reference_->linked = 0;
    }
    for (const auto &p : profiles_) {
        for (auto id : p->reads)
            sampleIndices_.push_back(p->ids[id]);
        if (!p->points) {
            reference_->linked += p->linked;
            for (const auto &key : p->shareKeys)
                ++reference_->sharedKeys[key];
        }
    }
    std::sort(sampleIndices_.begin(), sampleIndices_.end());
    sampleIndices_.erase(std::unique(sampleIndices_.begin(), sampleIndices_.end()), sampleIndices_.end());
    samples_.resize(boneCount);
    frame_.poses.resize(boneCount);
    frame_.written.resize(boneCount);
}

void PhysicsState::reset() {
    hasOrigin_ = false;
    for (auto &p : profiles_)
        p->restart = true;
}

const PhysicsFrame &PhysicsState::step(const Poses &animated, const Pose &componentWorld, double skinScale,
                                       double amplitude, double dt, bool enabled) {
    std::fill(frame_.written.begin(), frame_.written.end(), 0);
    frame_.ticks = frame_.resets = 0;
    if (!enabled || profiles_.empty() || amplitude <= 0) {
        reset();
        return frame_;
    }
    require(animated.size() == frame_.poses.size(), "invalid physics pose size");
    require(std::isfinite(dt) && dt >= 0 && std::isfinite(skinScale) && skinScale > 0 &&
                std::isfinite(amplitude) && finite(componentWorld),
            "invalid physics frame");
    amplitude = std::min(amplitude, 3.0);
    const auto origin = componentWorld.p;
    const auto basis = componentWorld.q;
    const auto inverse = basis.inverse();
    const auto factor = 100 * skinScale;
    const bool restart = !hasOrigin_ || (origin - origin_).squared() > 90000 || scale_ != skinScale;
    origin_ = origin;
    scale_ = skinScale;
    hasOrigin_ = true;
    for (auto id : sampleIndices_) {
        const auto &anim = animated[id];
        require(finite(anim), "non-finite animated physics input");
        const auto point = origin + basis.rotate(anim.p);
        const auto turn = normalized(basis * anim.q);
        samples_[id] = {{-point.x / factor, point.y / factor, point.z / factor},
                        {turn.x, -turn.y, -turn.z, turn.w}};
    }
    require(reference_ != nullptr, "physics reference solver is unavailable");
    Stack stack(reference_->lua);
    const auto scope = reference_ ? reference_->scope() : 0;
    for (auto &profile : profiles_) {
        const auto result = profile->step(samples_, dt, restart, scope);
        profile->restart = false;
        frame_.ticks += result.ticks;
        frame_.resets += result.reset;
        for (const auto id : profile->writes) {
            const auto global = profile->ids[id];
            const auto &o = profile->pose(id);
            const auto d = o.p - samples_[global].p;
            const auto point = Vec{-d.x, d.y, d.z} * factor;
            const auto rot = normalized(inverse * Quat{o.q.x, -o.q.y, -o.q.z, o.q.w});
            if (!finite({point, rot}) || point.squared() >= 62500 || std::abs(rot.w) > 1.001) {
                reset();
                throw std::runtime_error("Physics output diverged for variant " + profile->variant +
                                         " at node " + std::to_string(id));
            }
            const auto &base = animated[global];
            frame_.poses[global] = {base.p + inverse.rotate(point * amplitude),
                                    amplitude == 1 ? rot : scaleRotation(base.q, rot, amplitude)};
            frame_.written[global] = true;
        }
    }
    return frame_;
}

} // namespace ias::game
