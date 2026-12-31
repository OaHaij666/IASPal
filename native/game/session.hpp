#pragma once

#include "pose.hpp"
#include "wardrobe.hpp"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string_view>

namespace iaspal::game {

using Handle = std::uint64_t;

struct PlayerFrame {
    Handle player{};
    Handle controller{};
    Handle source{};
    Handle controlled{};
    double seconds{};
    bool mounted{};
    bool grounded{};
    bool inWorld{};
};

struct OriginalMesh {
    Handle object{};
    bool hidden{};
};

class GameApi {
public:
    virtual ~GameApi() = default;
    virtual PlayerFrame player() = 0;
    virtual bool valid(Handle handle) = 0;
    virtual std::vector<OriginalMesh> original_meshes(const PlayerFrame& frame) = 0;
    virtual void hide(Handle mesh, bool hidden) = 0;
    virtual int animation_tick(Handle mesh) = 0;
    virtual void animation_tick(Handle mesh, int option) = 0;
    virtual std::vector<SourceBone> reference(Handle source) = 0;
    virtual void sample(Handle source, const std::vector<std::string>& names,
                        const std::vector<bool>& needPositions, ias::Poses& output) = 0;
    virtual Transform world_transform(Handle source) = 0;
    virtual Handle create_mesh(const PlayerFrame& frame, const ComponentPlan& plan, Handle leader, bool preview) = 0;
    virtual void destroy(Handle player, Handle mesh) = 0;
    virtual void visibility(Handle mesh, bool visible) = 0;
    virtual void verify_palette(Handle mesh, std::size_t count) = 0;
    virtual void write(Handle mesh, std::size_t local_bone, const Transform& transform) = 0;
    virtual void face_frame(Handle, const Quat&) {}
    virtual void log(std::string_view message) = 0;
};

class Session {
public:
    Session(GameApi& game, std::filesystem::path mods);
    ~Session();
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

    void discover();
    void tick();
    Change action(const Action& input);
    void shutdown() noexcept;
    void abandon() noexcept;
    WardrobeModel model() const;
    Mode applied_mode() const noexcept { return outfit_ ? wardrobe_.mode() : Mode::Original; }
    Handle controller() const noexcept { return frame_.player ? frame_.controller : 0; }
    bool physics_available() const noexcept;

private:
    struct Outfit;
    void apply(const Change& change);
    void equip();
    void release() noexcept;
    void select();
    void track_originals();
    void hide_originals();
    void update_pose(double dt);
    void report(std::string_view status, const std::exception& error) noexcept;

    GameApi& game_;
    std::filesystem::path mods_;
    Wardrobe wardrobe_;
    std::unique_ptr<Outfit> outfit_;
    PlayerFrame frame_;
    Handle observed_{}, observedSource_{};
    double observedSince_{};
    bool scanned_{};
    bool retry_{true};
};

} // namespace iaspal::game
