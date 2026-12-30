#pragma once

#include "../solver.h"

#include <cstddef>
#include <memory>
#include <nlohmann/json_fwd.hpp>
#include <string>
#include <unordered_set>
#include <vector>

namespace ias::game {

struct PhysicsFrame {
    Poses poses;
    std::vector<unsigned char> written;
    unsigned ticks = 0;
    unsigned resets = 0;
};

struct PhysicsIssue {
    std::string variant;
    std::string reason;
};

// Each wardrobe session owns one. A profile's history is retained when
// unrelated clothing changes, and discarded when its own variant goes away.
class PhysicsState {
  public:
    PhysicsState();
    ~PhysicsState();
    PhysicsState(const PhysicsState &) = delete;
    PhysicsState &operator=(const PhysicsState &) = delete;
    void configure(const nlohmann::json &profiles, const std::unordered_set<std::string> &activeVariants,
                   std::size_t boneCount, const std::vector<std::string> &boneNames = {});
    void reset();
    // Poses are in UE component space (cm), with zero-based global indices.
    // The returned view belongs to this object until its next update.
    const PhysicsFrame &step(const Poses &animated, const Pose &componentWorld, double skinScale,
                             double amplitude, double dt, bool enabled = true);
    const std::vector<PhysicsIssue> &issues() const { return issues_; }
    bool active() const { return !profiles_.empty(); }

  private:
    struct SecondaryMotion;
    struct Profile;
    std::unique_ptr<SecondaryMotion> motion_;
    std::vector<std::unique_ptr<Profile>> profiles_;
    std::vector<PhysicsIssue> issues_;
    Poses samples_;
    std::vector<std::size_t> sampleIndices_;
    PhysicsFrame frame_;
    Vec origin_;
    double scale_ = 0;
    bool hasOrigin_ = false;
};

} // namespace ias::game
