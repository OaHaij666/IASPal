#pragma once

#include "pose.hpp"

#include <array>
#include <cstddef>
#include <filesystem>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <variant>
#include <vector>

#include <nlohmann/json.hpp>

namespace iaspal::game {

using Routes = std::map<std::string, std::string>;

struct Variant {
    std::string id;
    std::string label;
    Routes routes;
};

struct VariantGroup {
    std::string id;
    std::string label;
    std::string defaultId;
    std::string activeId;
    std::vector<Variant> options;
};

using ParameterValue = std::variant<std::string, double, std::array<double, 4>>;

struct MaterialParameter {
    std::string name;
    ParameterValue value;
};

struct MaterialBinding {
    std::string parentPath;
    std::vector<MaterialParameter> parameters;
    bool needsHeadFrame{};
};

struct MaterialPlan {
    std::size_t slot{};
    MaterialBinding binding;
    MaterialBinding clothFallback;
};

struct ComponentPlan {
    std::string id;
    std::string meshPath;
    std::optional<int> palette;
    std::vector<MaterialPlan> materials;
};

struct Skin {
    explicit Skin(nlohmann::json descriptor);

    nlohmann::json descriptor;
    std::string directory;
    std::string name;
    Routes chosen;
    std::vector<VariantGroup> groups;
    FaceState face;
    double physicsAmplitude{.65};
    bool physicsEnabled{true};

  private:
    friend class Wardrobe;
    std::map<std::string, ComponentPlan> componentPlans;
    std::map<std::string, std::string> sharedMeshes;
    std::map<std::string, std::vector<std::string>> followers;
    std::set<std::string> profileIds;
    bool hasGlobalPhysics{};
};

struct Selection {
    std::set<std::string> renderIds;
    std::set<std::string> chosenIds;
};

enum class Mode { Original, Worn, Preview };
enum class Command {
    PreviousSkin,
    NextSkin,
    Option,
    ResetOptions,
    Apply,
    Preview,
    Compensation,
    Physics,
    PhysicsAmplitudeSet,
    FaceSet,
    FaceOption,
    FaceReset
};

struct Action {
    Command command;
    std::size_t group{}; // Zero-based for Command::Option.
    int step{1};
    std::optional<double> value;
    std::string key;
};

struct Change {
    bool recreate{};    // Destroy old components and apply current mode.
    bool selection{};   // Update visible components/profiles without recreating existing ones.
    bool pose{};        // Force the next pose commit.
    bool resetMotion{}; // Reinitialize the motion reference when applying this change.
    bool firstPage{};   // Reset pagination after a skin change or reset.
};

struct WardrobeRow {
    std::string title;
    std::string value;
};

struct WardrobeModel {
    std::size_t index{}; // One-based when a skin exists, zero otherwise.
    std::size_t total{};
    std::string name;
    std::vector<WardrobeRow> groups;
    std::vector<FaceRow> face;
    Mode mode{Mode::Original};
    int physicsAmplitude{65};
    bool compensation{true};
    bool sim{};
    bool physics{};
};

class Wardrobe {
  public:
    // Scan the UE4SS Mods folder once per world entry or explicit rescan.
    // Invalid skins are skipped and reported individually.
    std::vector<std::string> discover(const std::filesystem::path& modsRoot);
    const Skin* current() const noexcept;
    Skin* current() noexcept;
    Mode mode() const noexcept { return mode_; }
    bool compensation() const noexcept { return compensation_; }
    bool automatic() const noexcept { return automatic_; }

    Selection selection() const;
    std::vector<const ComponentPlan*> components() const;
    WardrobeModel model() const;
    Change dispatch(const Action& action);

    // Applies the initial skin on the first ready player. Player loss should
    // keep the requested mode so the engine adapter can rebind that state.
    Change applyAutomatically();

  private:
    std::vector<Skin> skins_;
    std::size_t index_{};
    Mode mode_{Mode::Original};
    bool automatic_{true};
    bool compensation_{true};
};

} // namespace iaspal::game
