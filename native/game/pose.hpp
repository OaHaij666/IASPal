#pragma once

#include "../solver.h"
#include <nlohmann/json_fwd.hpp>

#include <array>
#include <cstddef>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace iaspal {

using Vec3 = ias::Vec;
using Quat = ias::Quat;
using Transform = ias::Pose;

struct SourceBone {
    std::string name;
    Transform reference; // component space, centimetres
};

struct PoseWrite {
    std::size_t bone;
    Transform transform;
};

struct FaceRow {
    std::string title, value, key;
    std::optional<double> fraction;
};

class FaceState {
public:
    explicit FaceState(const nlohmann::json& descriptor);
    void select(const std::set<std::string>& chosen);
    std::vector<FaceRow> rows() const;
    bool action(std::string_view op, std::string_view key = {}, std::optional<double> step = {});
    void advance(double dt);
    double weight(std::string_view id) const;

private:
    struct Channel {
        std::string id, name, source, group;
        double min = 0, max = 1, initial = 0, value = 0, weight = 0;
        double baseline = 0, scale = 1, threshold = .5, bias = 0;
        bool binary = false, mouth = false, distinct = false, visible = false;
    };
    std::vector<Channel> channels_;
    std::unordered_map<std::string, std::size_t> channels_by_id_;
    std::unordered_map<std::string, std::vector<std::size_t>> units_;
    std::vector<std::size_t> visible_, mouths_;
    std::optional<std::size_t> blink_;
    bool eyes_ = false, idle_ = false, default_eyes_ = false, default_idle_ = false;
    double time_ = 0, phase_ = 0, interval_ = 3.8, duration_ = .16;

    friend class Pose;
};

class Pose {
public:
    Pose(const nlohmann::json& descriptor, const std::vector<SourceBone>& reference);

    // Request these source names in this order for each animated frame.
    const std::vector<std::string>& source_names() const noexcept { return source_names_; }
    const std::vector<bool>& source_needs_positions() const noexcept { return need_position_; }
    const std::vector<std::string>& bone_names() const noexcept { return bone_names_; }
    const std::vector<std::size_t>& palette_bones(std::size_t palette) const { return palettes_.at(palette); }
    void select(const std::set<std::string>& chosen);
    void animate(const std::vector<Transform>& source, double dt, bool grounded, bool compensate, FaceState& face);
    const ias::Poses& animated() const noexcept { return animated_; }
    // Physics writes component transforms in global bone order. Empty written means no physics.
    const ias::Poses& compose(const ias::Poses& physics_poses, const std::vector<unsigned char>& written);
    // render_bones is the sorted, parent-complete union of loaded global palette indices.
    // Force a write when a new palette leader is loaded.
    const std::vector<PoseWrite>& writes(const std::vector<std::size_t>& render_bones, bool force = false);

private:
    struct Move {
        std::string fid, channel;
        Vec3 displacement;
        std::optional<std::size_t> index;
    };
    struct Bone {
        std::string name;
        std::optional<std::size_t> parent, source, twist;
        Vec3 ref, offset, active_offset;
        std::optional<Vec3> root_offset;
        Quat bind, correction, rotation;
        Transform sent, local;
        std::vector<Move> moves;
        std::vector<std::size_t> selected_moves;
        bool before_ik = false, changed = false;
    };
    struct Chain {
        std::size_t upper_bone, lower_bone, end_bone;
        std::optional<std::size_t> clavicle;
        double upper, lower;
        std::optional<Vec3> pole;
    };

    void bind_limbs(const std::unordered_map<std::string, std::size_t>& names);
    void forward(const std::vector<std::size_t>& order);
    void solve(Chain& chain, double weight);
    void bind_face(FaceState& face);
    std::vector<Bone> bones_;
    std::array<Chain, 4> chains_{};
    std::vector<std::string> source_names_, bone_names_;
    std::vector<bool> need_position_;
    std::vector<Transform> source_refs_, source_frames_;
    std::vector<Quat> source_delta_;
    std::vector<std::vector<std::size_t>> palettes_;
    std::vector<std::size_t> before_ik_, after_ik_, twists_, movers_;
    std::vector<unsigned char> simulated_;
    ias::Poses animated_, composed_;
    std::vector<PoseWrite> writes_;
    double leg_weight_ = 0;
    std::size_t frames_ = 0;
    bool has_physics_ = false, last_physics_ = false, force_ = true, rebind_face_ = true;
};

} // namespace iaspal
