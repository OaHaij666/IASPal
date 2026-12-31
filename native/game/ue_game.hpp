#pragma once

#include "engine.hpp"
#include "session.hpp"

#include <map>
#include <unordered_map>

namespace iaspal::game {

class UnrealGame final : public GameApi {
public:
    using Logger = void (*)(std::string_view);
    UnrealGame(Engine& engine, Logger logger) : engine_(engine), logger_(logger) {}
    Object* object(Handle handle);
    PlayerFrame player() override;
    bool valid(Handle handle) override;
    std::vector<OriginalMesh> original_meshes(const PlayerFrame& frame) override;
    void hide(Handle mesh, bool hidden) override;
    int animation_tick(Handle mesh) override;
    void animation_tick(Handle mesh, int option) override;
    std::vector<SourceBone> reference(Handle source) override;
    void sample(Handle source, const std::vector<std::string>& names,
                const std::vector<bool>& needPositions, ias::Poses& output) override;
    Transform world_transform(Handle source) override;
    Handle create_mesh(const PlayerFrame& frame, const ComponentPlan& plan, Handle leader, bool preview) override;
    void destroy(Handle player, Handle mesh) override;
    void visibility(Handle mesh, bool visible) override;
    void verify_palette(Handle mesh, std::size_t count) override;
    void write(Handle mesh, std::size_t localBone, const Transform& transform) override;
    void face_frame(Handle mesh, const Quat& rotation) override;
    void log(std::string_view message) override;

private:
    Handle remember(Object* object);
    Object* require(Handle handle);
    Object* controller();
    Object* try_object(Object* caller, std::wstring_view function);
    Object* cached_object(WeakObject& weak, std::wstring_view path);
    void remember_rider(Object* human);
    bool is_riding(Object* human, double now);
    void apply_material(Handle handle, Object* component, const MaterialPlan& material);
    Object* load_cached(const std::string& path);

    Engine& engine_;
    Logger logger_;
    WeakObject controller_, rider_, riderComponent_;
    WeakObject playerClass_, palClass_, riderClass_, gameplayStatics_;
    double nextRiderScan_{};
    Handle nextHandle_{1};
    std::map<Handle, WeakObject> objects_;
    std::unordered_map<Object*, Handle> reverse_;
    std::unordered_map<std::string, Object*> assets_;
    struct FaceMaterials {
        std::vector<WeakObject> instances;
        std::optional<Quat> last;
    };
    std::unordered_map<Handle, FaceMaterials> faces_;
    std::map<std::size_t, Name> poseBoneNames_;
    std::unordered_map<std::string, Name> sourceBoneNames_;
    Handle lastPlayer_{};
    Handle lastSource_{};
    bool inWorld_{};
    double lastPlayerTime_{}, detachedTime_{};
};

} // namespace iaspal::game
