#include "ue_game.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace iaspal::game {
namespace {

std::wstring bone_name(std::size_t local) {
    auto digits = std::to_wstring(local);
    if (digits.size() < 3) digits.insert(0, 3 - digits.size(), L'0');
    return L"j" + digits;
}

constexpr auto playerClass = L"/Script/Pal.PalPlayerCharacter";
constexpr auto palClass = L"/Script/Pal.PalCharacter";
constexpr auto gameplayStatics = L"/Script/Engine.Default__GameplayStatics";

} // namespace

Handle UnrealGame::remember(Object* object) {
    if (!engine_.valid(object)) return 0;
    const auto found = reverse_.find(object);
    if (found != reverse_.end()) {
        if (objects_.at(found->second).get() == object) return found->second;
        faces_.erase(found->second);
        objects_.erase(found->second);
        reverse_.erase(found);
    }
    const auto id = nextHandle_++;
    objects_.emplace(id, engine_.weak(object));
    reverse_.emplace(object, id);
    return id;
}

Object* UnrealGame::object(Handle handle) {
    const auto found = objects_.find(handle);
    return found == objects_.end() ? nullptr : found->second.get();
}

bool UnrealGame::valid(Handle handle) {
    if (engine_.valid(object(handle))) return true;
    faces_.erase(handle);
    return false;
}

Object* UnrealGame::require(Handle handle) {
    auto* result = object(handle);
    if (!engine_.valid(result)) throw std::runtime_error("IASPal component is no longer valid");
    return result;
}

Object* UnrealGame::try_object(Object* caller, std::wstring_view function) {
    return engine_.has_function(caller, function) ? engine_.call<Object*>(caller, function) : nullptr;
}

Object* UnrealGame::cached_object(WeakObject& weak, std::wstring_view path) {
    if (auto* cached = weak.get()) return cached;
    auto* found = engine_.find(path);
    if (engine_.valid(found)) weak = engine_.weak(found);
    return found;
}

void UnrealGame::remember_rider(Object* human) {
    if (human && rider_.get() == human) return;
    rider_ = engine_.weak(human);
    riderComponent_ = {};
    nextRiderScan_ = 0;
}

bool UnrealGame::is_riding(Object* human, double now) {
    auto* component = riderComponent_.get();
    if (!component && now >= nextRiderScan_) {
        // The rider component can appear after the character starts loading.
        // Retry an absent/destroyed component without scanning every frame.
        nextRiderScan_ = now + .25;
        if (auto* cls = cached_object(riderClass_, L"/Script/Pal.PalRiderComponent")) {
            component = engine_.call<Object*>(human, L"GetComponentByClass", [&](Engine::Args& args) {
                args.set(L"ComponentClass", cls);
            });
            if (engine_.has_function(component, L"IsRiding"))
                riderComponent_ = engine_.weak(component);
            else
                component = nullptr;
        }
    }
    return component && engine_.call<bool>(component, L"IsRiding");
}

Object* UnrealGame::controller() {
    auto* cached = controller_.get();
    if (engine_.valid(cached)) return cached;
    for (auto* candidate : engine_.find_all(L"PlayerController")) {
        if (engine_.valid(candidate) && engine_.call<bool>(candidate, L"IsLocalPlayerController")) {
            controller_ = engine_.weak(candidate);
            remember_rider(nullptr);
            return candidate;
        }
    }
    return nullptr;
}

PlayerFrame UnrealGame::player() {
    auto* pc = controller();
    if (!engine_.valid(pc)) return {};
    auto* controlled = engine_.get<Object*>(pc, L"Pawn");
    auto* human = controlled;
    auto* humanClass = cached_object(playerClass_, playerClass);
    const bool controlledValid = engine_.valid(controlled);
    bool mounted = false;
    if (!controlledValid || !engine_.is_a(controlled, humanClass)) {
        if (!controlledValid) {
            human = rider_.get();
        } else if (engine_.is_a(controlled, cached_object(palClass_, palClass))) {
            human = try_object(pc, L"GetDefaultPlayerCharacter");
            if (!engine_.is_a(human, humanClass)) human = try_object(pc, L"GetRiderCharacter");
            if (!engine_.is_a(human, humanClass)) human = rider_.get();
        }
        if (!engine_.is_a(human, humanClass)) return {};
        mounted = true;
    }
    remember_rider(human);
    auto* source = try_object(human, L"GetMainMesh");
    if (!engine_.valid(source)) return {};
    const Handle id = remember(human);
    auto* clock = cached_object(gameplayStatics_, gameplayStatics);
    const double now = engine_.call<double>(clock, L"GetTimeSeconds", [&](Engine::Args& args) {
        args.set(L"WorldContextObject", human);
    });
    if (id != lastPlayer_ || now < lastPlayerTime_) {
        detachedTime_ = now;
        nextRiderScan_ = now;
    }
    if (controlledValid) detachedTime_ = now;
    if (!controlledValid && now - detachedTime_ > 1.0) return {};
    const auto sourceId = remember(source);
    if (id != lastPlayer_ || sourceId != lastSource_ || now < lastPlayerTime_) {
        const auto name = engine_.full_name(human);
        inWorld_ = name.find(L"/Maps/MainWorld") != std::wstring::npos;
        lastSource_ = sourceId;
        lastPlayer_ = id;
    }
    lastPlayerTime_ = now;

    if (!mounted) mounted = is_riding(human, now);

    const auto movement = engine_.get<Object*>(human, L"CharacterMovement");
    const bool grounded = engine_.valid(movement) && engine_.call<bool>(movement, L"IsMovingOnGround");
    return {id, remember(pc), sourceId, remember(controlled), now, mounted, grounded, inWorld_};
}

std::vector<OriginalMesh> UnrealGame::original_meshes(const PlayerFrame& frame) {
    auto* human = require(frame.player);
    auto* head = try_object(human, L"GetHeadMesh");
    auto* cls = engine_.find(L"/Script/Engine.SkeletalMeshComponent");
    auto objects = engine_.call<std::vector<Object*>>(human, L"K2_GetComponentsByClass", [&](Engine::Args& args) {
        args.set(L"ComponentClass", cls);
    });
    const auto source = require(frame.source);
    std::vector<OriginalMesh> result;
    for (auto* mesh : objects) {
        if (!engine_.valid(mesh)) continue;
        const auto name = engine_.name(mesh);
        const bool playerSlot = name == L"CharacterMesh0" || name == L"HeadMesh" ||
                                name == L"HairMesh" || name == L"HairAttachAccessory";
        auto* asset = try_object(mesh, L"GetSkeletalMeshAsset");
        if (mesh == source || mesh == head || playerSlot ||
            (engine_.valid(asset) && engine_.full_name(asset).find(L"/Character/Player/") != std::wstring::npos)) {
            result.push_back({remember(mesh), engine_.get<bool>(mesh, L"bHiddenInGame")});
        }
    }
    return result;
}

void UnrealGame::hide(Handle mesh, bool hidden) {
    auto* object = require(mesh);
    if (engine_.get<bool>(object, L"bHiddenInGame") == hidden) return;
    engine_.call<void>(object, L"SetHiddenInGame", [&](Engine::Args& args) {
        args.set(L"NewHidden", hidden);
        args.set(L"bPropagateToChildren", false);
    });
}

int UnrealGame::animation_tick(Handle mesh) {
    return engine_.get<std::uint8_t>(require(mesh), L"VisibilityBasedAnimTickOption");
}

void UnrealGame::animation_tick(Handle mesh, int option) {
    engine_.set(require(mesh), L"VisibilityBasedAnimTickOption", static_cast<std::uint8_t>(option));
}

std::vector<SourceBone> UnrealGame::reference(Handle handle) {
    auto* source = require(handle);
    const auto count = engine_.call<std::int32_t>(source, L"GetNumBones");
    if (count <= 0 || count > 4096) throw std::runtime_error("Unexpected player reference skeleton size");
    std::vector<SourceBone> result;
    result.reserve(static_cast<std::size_t>(count));
    std::map<std::wstring, Transform> absolute;

    for (std::int32_t i = 0; i < count; ++i) {
        const auto name = engine_.call<std::wstring>(source, L"GetBoneName", [&](Engine::Args& args) {
            args.set(L"BoneIndex", i);
        });
        const auto parent = engine_.call<std::wstring>(source, L"GetParentBone", [&](Engine::Args& args) {
            args.set(L"BoneName", name);
        });
        auto transform = engine_.call<Transform>(source, L"GetRefPoseTransform", [&](Engine::Args& args) {
            args.set(L"BoneIndex", i);
        });
        if (parent != L"None" && !parent.empty()) {
            const auto& base = absolute.at(parent);
            transform = {base.p + base.q.rotate(transform.p), base.q * transform.q};
        }
        absolute.emplace(name, transform);
        result.push_back({narrow(name), transform});
    }
    return result;
}

void UnrealGame::sample(Handle handle, const std::vector<std::string>& names,
                        const std::vector<bool>& needPositions, ias::Poses& output) {
    auto* source = require(handle);
    output.resize(names.size());
    for (std::size_t i = 0; i < names.size(); ++i) {
        auto found = sourceBoneNames_.find(names[i]);
        if (found == sourceBoneNames_.end()) {
            found = sourceBoneNames_.emplace(names[i], engine_.key(widen(names[i]))).first;
        }
        output[i] = engine_.call<Transform>(source, L"GetSocketTransform", [&](Engine::Args& args) {
            args.set(L"InSocketName", found->second);
            args.set(L"TransformSpace", std::uint8_t{2});
        });
        if (!needPositions[i]) output[i].p = {};
    }
}

Transform UnrealGame::world_transform(Handle source) {
    return engine_.call<Transform>(require(source), L"GetSocketTransform", [&](Engine::Args& args) {
        args.set(L"InSocketName", std::wstring{L"None"});
        args.set(L"TransformSpace", std::uint8_t{0});
    });
}

Object* UnrealGame::load_cached(const std::string& path) {
    const auto found = assets_.find(path);
    if (found != assets_.end()) return found->second;
    auto* asset = engine_.load(widen(path));
    assets_.emplace(path, asset);
    return asset;
}

void UnrealGame::apply_material(Handle handle, Object* component, const MaterialPlan& material) {
    auto* parent = load_cached(material.binding.parentPath);
    const auto* binding = &material.binding;
    if (!engine_.valid(parent)) {
        if (binding->parentPath.find("/Game/IASPalEFS/") == 0) {
            throw std::runtime_error("Missing cooked EFS material " + binding->parentPath);
        }
        binding = &material.clothFallback;
        parent = load_cached(binding->parentPath);
    }
    if (!engine_.valid(parent)) throw std::runtime_error("Missing Palworld material parent");
    auto* instance = engine_.call<Object*>(component, L"CreateDynamicMaterialInstance", [&](Engine::Args& args) {
        args.set(L"ElementIndex", static_cast<std::int32_t>(material.slot));
        args.set(L"SourceMaterial", parent);
        args.set(L"OptionalName", std::wstring{L"None"});
    });
    if (!engine_.valid(instance)) throw std::runtime_error("Could not create a material instance");
    if (binding->needsHeadFrame) faces_[handle].instances.push_back(engine_.weak(instance));
    for (const auto& param : binding->parameters) {
        const auto name = widen(param.name);
        if (const auto* path = std::get_if<std::string>(&param.value)) {
            auto* texture = load_cached(*path);
            if (!engine_.valid(texture)) throw std::runtime_error("Missing texture " + *path);
            engine_.call<void>(instance, L"SetTextureParameterValue", [&](Engine::Args& args) {
                args.set(L"ParameterName", name);
                args.set(L"Value", texture);
            });
        } else if (const auto* scalar = std::get_if<double>(&param.value)) {
            engine_.call<void>(instance, L"SetScalarParameterValue", [&](Engine::Args& args) {
                args.set(L"ParameterName", name);
                args.set(L"Value", *scalar);
            });
        } else {
            engine_.call<void>(instance, L"SetVectorParameterValue", [&](Engine::Args& args) {
                args.set(L"ParameterName", name);
                args.set(L"Value", std::get<std::array<double, 4>>(param.value));
            });
        }
    }
}

Handle UnrealGame::create_mesh(const PlayerFrame& frame, const ComponentPlan& plan, Handle leader, bool preview) {
    assets_.clear();
    auto* pawn = require(frame.player);
    auto* source = require(frame.source);
    auto* mesh = load_cached(plan.meshPath);
    if (!engine_.valid(mesh)) throw std::runtime_error("Missing mesh " + plan.meshPath);
    auto* cls = engine_.find(L"/Script/Engine.PoseableMeshComponent");
    if (!engine_.valid(cls)) throw std::runtime_error("PoseableMeshComponent is unavailable");
    auto* visual = engine_.call<Object*>(pawn, L"AddComponentByClass", [&](Engine::Args& args) {
        args.set(L"Class", cls);
        args.set(L"bManualAttachment", true);
        args.set(L"RelativeTransform", Transform{});
        args.set(L"bDeferredFinish", false);
    });
    const auto id = remember(visual);
    if (!id) throw std::runtime_error("Could not add poseable mesh");
    try {
        visibility(id, false);
        engine_.call<void>(visual, L"SetCollisionEnabled", [](Engine::Args& args) {
            args.set(L"NewType", std::uint8_t{0});
        });
        engine_.call<void>(visual, L"SetSkinnedAssetAndUpdate", [&](Engine::Args& args) {
            args.set(L"NewMesh", mesh);
            args.set(L"bReinitPose", true);
        });
        if (!engine_.call<bool>(visual, L"K2_AttachToComponent", [&](Engine::Args& args) {
            args.set(L"Parent", source);
            args.set(L"SocketName", std::wstring{L"None"});
            args.set(L"LocationRule", std::uint8_t{2});
            args.set(L"RotationRule", std::uint8_t{2});
            args.set(L"ScaleRule", std::uint8_t{2});
            args.set(L"bWeldSimulatedBodies", false);
        })) throw std::runtime_error("Could not attach poseable mesh");
        if (preview) engine_.call<void>(visual, L"K2_SetRelativeLocation", [](Engine::Args& args) {
            args.set(L"NewLocation", Vec3{70, 0, 0});
            args.set(L"bSweep", false);
            args.set(L"bTeleport", true);
        });
        if (leader) engine_.call<void>(visual, L"SetLeaderPoseComponent", [&](Engine::Args& args) {
            args.set(L"NewLeaderBoneComponent", require(leader));
            args.set(L"bForceUpdate", true);
            args.set(L"bInFollowerShouldTickPose", false);
        });
        else animation_tick(id, 0);
        for (const auto& material : plan.materials) apply_material(id, visual, material);
    } catch (...) {
        try { destroy(frame.player, id); } catch (...) {}
        assets_.clear();
        throw;
    }
    assets_.clear();
    return id;
}

void UnrealGame::destroy(Handle player, Handle mesh) {
    faces_.erase(mesh);
    auto* component = require(mesh);
    engine_.call<void>(component, L"K2_DestroyComponent", [&](Engine::Args& args) {
        args.set(L"Object", object(player));
    });
    objects_.erase(mesh);
    reverse_.erase(component);
}

void UnrealGame::face_frame(Handle handle, const Quat& rotation) {
    const auto found = faces_.find(handle);
    if (found == faces_.end()) return;
    auto& face = found->second;
    if (face.last) {
        const auto& last = *face.last;
        const double dot = last.x * rotation.x + last.y * rotation.y + last.z * rotation.z + last.w * rotation.w;
        if (std::abs(dot) > 0.9999995) return;
    }
    static constexpr std::array axes{Vec3{0, 1, 0}, Vec3{1, 0, 0}, Vec3{0, 0, 1}};
    static constexpr std::array names{L"HeadForward", L"HeadRight", L"HeadUp"};
    for (const auto& weak : face.instances) {
        auto* mid = weak.get();
        if (!engine_.valid(mid)) continue;
        for (std::size_t i = 0; i < axes.size(); ++i) {
            const auto axis = rotation.rotate(axes[i]);
            engine_.call<void>(mid, L"SetVectorParameterValue", [&](Engine::Args& args) {
                args.set(L"ParameterName", std::wstring(names[i]));
                args.set(L"Value", std::array<double, 4>{axis.x, axis.y, axis.z, 0});
            });
        }
    }
    face.last = rotation;
}

void UnrealGame::visibility(Handle mesh, bool visible) {
    auto* component = require(mesh);
    if (visible) hide(mesh, false);
    engine_.call<void>(component, L"SetVisibility", [&](Engine::Args& args) {
        args.set(L"bNewVisibility", visible);
        args.set(L"bPropagateToChildren", false);
    });
}

void UnrealGame::verify_palette(Handle mesh, std::size_t count) {
    auto* component = require(mesh);
    for (std::size_t i = 1; i <= count; ++i) {
        auto name = poseBoneNames_.find(i);
        if (name == poseBoneNames_.end()) {
            name = poseBoneNames_.emplace(i, engine_.key(bone_name(i))).first;
        }
        const auto index = engine_.call<std::int32_t>(component, L"GetBoneIndex", [&](Engine::Args& args) {
            args.set(L"BoneName", name->second);
        });
        if (index != static_cast<std::int32_t>(i)) throw std::runtime_error("Unexpected palette bone index");
    }
}

void UnrealGame::write(Handle mesh, std::size_t localBone, const Transform& transform) {
    auto* component = require(mesh);
    engine_.call<void>(component, L"SetBoneTransformByName", [&](Engine::Args& args) {
        args.set(L"BoneName", poseBoneNames_.at(localBone));
        args.set(L"InTransform", transform);
        args.set(L"BoneSpace", std::uint8_t{1});
    });
}

void UnrealGame::log(std::string_view message) {
    if (logger_) logger_(message);
}

} // namespace iaspal::game
