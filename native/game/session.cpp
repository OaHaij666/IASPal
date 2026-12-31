#include "session.hpp"
#include "physics.hpp"

#include <algorithm>
#include <map>
#include <stdexcept>
#include <unordered_set>

namespace iaspal::game {

struct Session::Outfit {
    struct Mesh {
        Handle object;
        int palette;
        bool needsHeadFrame;
        bool visible{};
    };
    struct Writer {
        Handle object;
        std::size_t localBone;
    };

    Outfit(const PlayerFrame& frame, const Skin& skin, std::vector<SourceBone> reference, bool showPreview)
        : player(frame.player), source(frame.source), controlled(frame.controlled), preview(showPreview),
          mounted(frame.mounted), last(frame.seconds), nextScan(frame.seconds),
          pose(skin.descriptor, reference) {}

    Handle player, source, controlled;
    bool preview, mounted, force{true}, physicsFailed{};
    double last, nextScan;
    std::optional<int> originalTick;
    Pose pose;
    ias::game::PhysicsState physics;
    ias::Poses samples;
    std::map<std::string, Mesh> meshes;
    std::map<int, Handle> leaders;
    std::map<std::size_t, std::vector<Writer>> writers;
    std::vector<std::size_t> render;
    std::map<Handle, bool> originals;
    std::optional<std::size_t> head;
    Quat inverseHeadBind;
};

Session::Session(GameApi& game, std::filesystem::path mods) : game_(game), mods_(std::move(mods)) {}
Session::~Session() { release(); }

void Session::report(std::string_view status, const std::exception& error) noexcept {
    try { game_.log(std::string(status) + error.what()); } catch (...) {}
}

void Session::discover() {
    if (scanned_) return;
    for (const auto& error : wardrobe_.discover(mods_)) game_.log(error);
    scanned_ = true;
}

void Session::shutdown() noexcept {
    release();
    frame_ = {};
}

void Session::abandon() noexcept {
    outfit_.reset();
    frame_ = {};
}

WardrobeModel Session::model() const {
    auto result = wardrobe_.model();
    if (!outfit_) result.mode = Mode::Original;
    result.sim = physics_available();
    result.physics = result.sim && !outfit_->physicsFailed && wardrobe_.current()->physicsEnabled;
    return result;
}

bool Session::physics_available() const noexcept {
    return outfit_ && outfit_->physics.active();
}

void Session::release() noexcept {
    auto outfit = std::move(outfit_);
    if (!outfit) return;
    auto cleanup = [&](auto fn) {
        try { fn(); } catch (const std::exception& error) { report("Cleanup: ", error); }
    };
    for (const auto& original : outfit->originals) {
        cleanup([&] { if (game_.valid(original.first)) game_.hide(original.first, original.second); });
    }
    if (outfit->originalTick) {
        cleanup([&] {
            if (game_.valid(outfit->source)) game_.animation_tick(outfit->source, *outfit->originalTick);
        });
    }
    for (const auto& entry : outfit->meshes) {
        const auto mesh = entry.second.object;
        cleanup([&] { if (game_.valid(mesh)) game_.visibility(mesh, false); });
        cleanup([&] { if (game_.valid(mesh)) game_.destroy(outfit->player, mesh); });
    }
}

void Session::track_originals() {
    auto& outfit = *outfit_;
    for (auto it = outfit.originals.begin(); it != outfit.originals.end();) {
        if (!game_.valid(it->first)) it = outfit.originals.erase(it);
        else ++it;
    }
    for (const auto& mesh : game_.original_meshes(frame_)) {
        if (game_.valid(mesh.object)) outfit.originals.emplace(mesh.object, mesh.hidden);
    }
}

void Session::hide_originals() {
    auto& outfit = *outfit_;
    if (game_.animation_tick(outfit.source) != 0) game_.animation_tick(outfit.source, 0);
    for (const auto& [mesh, hidden] : outfit.originals) {
        if (game_.valid(mesh)) game_.hide(mesh, true);
    }
}

void Session::select() {
    auto& outfit = *outfit_;
    auto& skin = *wardrobe_.current();
    const auto selection = wardrobe_.selection();
    bool addedLeader = false;
    for (const auto* plan : wardrobe_.components()) {
        if (outfit.meshes.count(plan->id)) continue;
        const int palette = plan->palette.value_or(0);
        const auto leader = outfit.leaders.find(palette);
        const Handle mesh = game_.create_mesh(frame_, *plan,
            leader == outfit.leaders.end() ? 0 : leader->second, outfit.preview);
        if (!mesh) throw std::runtime_error("Could not create " + plan->id);
        const auto hasFace = std::any_of(plan->materials.begin(), plan->materials.end(),
            [](const auto& material) { return material.binding.needsHeadFrame; });
        if (hasFace && !outfit.head) {
            const auto& names = outfit.pose.bone_names();
            const auto it = std::find(names.begin(), names.end(), "head");
            if (it != names.end()) {
                outfit.head = static_cast<std::size_t>(it - names.begin());
                const auto& q = skin.descriptor.at("bones").at(*outfit.head).at("q");
                outfit.inverseHeadBind = Quat{
                    q[0].get<double>(), -q[1].get<double>(), -q[2].get<double>(), q[3].get<double>()}.inverse();
            }
        }
        outfit.meshes.emplace(plan->id, Outfit::Mesh{mesh, palette, hasFace});
        if (leader != outfit.leaders.end()) continue;
        addedLeader = true;
        outfit.leaders.emplace(palette, mesh);
        const auto& bones = outfit.pose.palette_bones(static_cast<std::size_t>(palette ? palette - 1 : 0));
        game_.verify_palette(mesh, bones.size());
        for (std::size_t i = 0; i < bones.size(); ++i) {
            outfit.writers[bones[i]].push_back({mesh, i + 1});
        }
    }
    if (outfit.leaders.empty()) throw std::runtime_error("The outfit has no visible mesh");
    outfit.render.clear();
    for (const auto& row : outfit.writers) outfit.render.push_back(row.first);
    outfit.pose.select(selection.renderIds);
    const auto profiles = skin.descriptor.find("profiles");
    if (profiles != skin.descriptor.end() && profiles->is_array()) {
        std::unordered_set<std::string> active(selection.renderIds.begin(), selection.renderIds.end());
        outfit.physics.configure(*profiles, active, outfit.pose.animated().size(), outfit.pose.bone_names());
        for (const auto& issue : outfit.physics.issues()) {
            game_.log("Skipped physics for " + skin.name + " (" + issue.variant + "): " + issue.reason);
        }
    }
    outfit.force = true;
    for (auto& [id, mesh] : outfit.meshes) mesh.visible = selection.renderIds.count(id) != 0;
    if (addedLeader || outfit.head) {
        const auto dt = std::max(0.0, frame_.seconds - outfit.last);
        outfit.last = frame_.seconds;
        update_pose(dt);
    }
    for (const auto& entry : outfit.meshes) {
        game_.visibility(entry.second.object, entry.second.visible);
    }
}

void Session::equip() {
    auto* skin = wardrobe_.current();
    if (!skin || !frame_.player || !frame_.source || wardrobe_.mode() == Mode::Original) return;
    const bool preview = wardrobe_.mode() == Mode::Preview;
    auto reference = game_.reference(frame_.source);
    outfit_ = std::make_unique<Outfit>(frame_, *skin, std::move(reference), preview);
    if (!preview) {
        outfit_->originalTick = game_.animation_tick(frame_.source);
        track_originals();
    }
    select();
    if (!preview) hide_originals();
}

void Session::update_pose(double dt) {
    auto& outfit = *outfit_;
    auto& skin = *wardrobe_.current();
    game_.sample(outfit.source, outfit.pose.source_names(), outfit.pose.source_needs_positions(), outfit.samples);
    outfit.pose.animate(outfit.samples, dt, frame_.grounded, wardrobe_.compensation(), skin.face);
    ias::Poses const* poses = nullptr;
    const std::vector<unsigned char>* written = nullptr;
    std::optional<Transform> world;
    if (skin.physicsEnabled && outfit.physics.active() && !outfit.physicsFailed) {
        try {
            world = game_.world_transform(outfit.source);
            const auto& simulated = outfit.physics.step(outfit.pose.animated(), *world,
                skin.descriptor.value("scale", 1.0), skin.physicsAmplitude, dt);
            poses = &simulated.poses;
            written = &simulated.written;
        } catch (const std::exception& error) {
            outfit.physicsFailed = true;
            report("Physics disabled for this outfit: ", error);
        }
    }
    const ias::Poses empty;
    const std::vector<unsigned char> unwritten;
    const auto& composed = outfit.pose.compose(poses ? *poses : empty, written ? *written : unwritten);
    if (outfit.head) {
        if (!world) world = game_.world_transform(outfit.source);
        const auto rotation = world->q * composed[*outfit.head].q * outfit.inverseHeadBind;
        for (const auto& entry : outfit.meshes) {
            const auto& mesh = entry.second;
            if (mesh.visible && mesh.needsHeadFrame) game_.face_frame(mesh.object, rotation);
        }
    }
    for (const auto& change : outfit.pose.writes(outfit.render, outfit.force)) {
        for (const auto& writer : outfit.writers.at(change.bone)) {
            game_.write(writer.object, writer.localBone, change.transform);
        }
    }
    outfit.force = false;
}

void Session::apply(const Change& change) {
    if (change.recreate) {
        release();
        equip();
        return;
    }
    if (!outfit_) return;
    if (change.resetMotion) {
        outfit_->physics.reset();
        outfit_->physicsFailed = false;
    }
    if (change.selection) select();
    else if (change.pose) outfit_->force = true;
}

Change Session::action(const Action& input) {
    try {
        if (!scanned_) discover();
        const bool physicsAction = input.command == Command::Physics || input.command == Command::PhysicsAmplitudeSet;
        if (physicsAction && !physics_available()) return {};
        if (!outfit_ && !retry_ && wardrobe_.mode() != Mode::Original &&
            (input.command == Command::Apply || input.command == Command::Preview)) {
            const auto toggle = wardrobe_.mode() == Mode::Worn ? Command::Apply : Command::Preview;
            wardrobe_.dispatch(Action{toggle, 0, 1, {}, {}});
        }
        retry_ = true;
        const auto change = wardrobe_.dispatch(input);
        apply(change);
        return change;
    } catch (const std::exception& error) {
        report("Wardrobe action failed: ", error);
        retry_ = false;
        release();
        if (wardrobe_.mode() != Mode::Original) {
            const auto toggle = wardrobe_.mode() == Mode::Worn ? Command::Apply : Command::Preview;
            wardrobe_.dispatch(Action{toggle, 0, 1, {}, {}});
        }
        return {};
    }
}

void Session::tick() {
    try {
        frame_ = game_.player();
        if (!frame_.player || !frame_.source) {
            observed_ = observedSource_ = 0;
            release();
            return;
        }
        if (observed_ != frame_.player || observedSource_ != frame_.source) {
            observed_ = frame_.player;
            observedSource_ = frame_.source;
            observedSince_ = frame_.seconds;
            retry_ = true;
        }
        if (!scanned_) discover();
        if (outfit_ && (outfit_->player != frame_.player || outfit_->source != frame_.source ||
                        std::any_of(outfit_->meshes.begin(), outfit_->meshes.end(),
                            [&](const auto& mesh) { return !game_.valid(mesh.second.object); }))) {
            release();
            observedSince_ = frame_.seconds;
        }
        if (!outfit_) {
            if (retry_ && frame_.inWorld && frame_.seconds - observedSince_ >= 1.5) {
                if (!wardrobe_.automatic()) equip();
                else apply(wardrobe_.applyAutomatically());
            }
            return;
        }
        auto& outfit = *outfit_;
        const double dt = std::max(0.0, frame_.seconds - outfit.last);
        outfit.last = frame_.seconds;
        const bool changed = outfit.controlled != frame_.controlled || outfit.mounted != frame_.mounted;
        if (changed) {
            outfit.controlled = frame_.controlled;
            outfit.mounted = frame_.mounted;
            outfit.physics.reset();
            outfit.force = true;
            const auto selection = wardrobe_.selection();
            for (const auto& [id, mesh] : outfit.meshes) {
                game_.visibility(mesh.object, selection.renderIds.count(id) != 0);
            }
        }
        if (!outfit.preview) {
            if (changed || frame_.seconds >= outfit.nextScan) {
                track_originals();
                outfit.nextScan = frame_.seconds + .25;
            }
            hide_originals();
        }
        if (dt > 0 || outfit.force) update_pose(dt);
    } catch (const std::exception& error) {
        report("Wardrobe update failed: ", error);
        retry_ = false;
        release();
    }
}

} // namespace iaspal::game
