#include "session.hpp"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>

using namespace iaspal;
using namespace iaspal::game;

namespace {

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct MockGame final : GameApi {
    PlayerFrame frame{1, 2, 3, 1, 0, false, true, true};
    std::map<Handle, bool> hidden{{3, false}, {4, true}, {5, false}};
    std::map<Handle, bool> visible;
    std::vector<SourceBone> rest;
    std::vector<std::string> errors;
    Handle next{10};
    int tickOption{2};
    std::size_t written{};
    bool laterHair{}, failCreation{};

    PlayerFrame player() override { return frame; }
    bool valid(Handle handle) override { return (handle > 0 && handle <= 5) || visible.count(handle); }
    std::vector<OriginalMesh> original_meshes(const PlayerFrame&) override {
        std::vector<OriginalMesh> result{{3, hidden.at(3)}, {4, hidden.at(4)}};
        if (laterHair) result.push_back({5, hidden.at(5)});
        return result;
    }
    void hide(Handle mesh, bool value) override { hidden.at(mesh) = value; }
    int animation_tick(Handle) override { return tickOption; }
    void animation_tick(Handle, int value) override { tickOption = value; }
    std::vector<SourceBone> reference(Handle) override { return rest; }
    void sample(Handle, const std::vector<std::string>& names,
                const std::vector<bool>&, ias::Poses& output) override {
        output.clear();
        for (const auto& name : names) {
            const auto row = std::find_if(rest.begin(), rest.end(), [&](const auto& bone) { return bone.name == name; });
            check(row != rest.end(), "unknown source bone");
            output.push_back(row->reference);
        }
    }
    Transform world_transform(Handle) override { return {}; }
    Handle create_mesh(const PlayerFrame&, const ComponentPlan&, Handle, bool) override {
        if (failCreation) throw std::runtime_error("simulated mesh load failure");
        visible.emplace(next, false);
        return next++;
    }
    void destroy(Handle, Handle mesh) override { visible.erase(mesh); }
    void visibility(Handle mesh, bool state) override { visible.at(mesh) = state; }
    void verify_palette(Handle, std::size_t count) override { check(count == rest.size(), "wrong palette"); }
    void write(Handle mesh, std::size_t, const Transform&) override {
        check(visible.count(mesh) != 0, "write to a destroyed mesh");
        ++written;
    }
    void log(std::string_view value) override { errors.emplace_back(value); }
};

struct Catalog {
    std::filesystem::path path = std::filesystem::temp_directory_path() /
        ("iaspal-session-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    ~Catalog() {
        std::error_code error;
        std::filesystem::remove_all(path, error);
    }
};

nlohmann::json descriptor(MockGame& game) {
    using nlohmann::json;
    auto bones = json::array();
    auto add = [&](std::string target, std::string source, std::size_t parent, ias::Vec p) {
        bones.push_back({{"name", target}, {"parent", parent}, {"p", {p.x, p.y, p.z}}, {"q", {0, 0, 0, 1}}});
        game.rest.push_back({std::move(source), {p, {}}});
        return bones.size();
    };
    const auto root = add("root", "root", 0, {0, 0, 0});
    const auto hips = add("hips", "pelvis", root, {0, 0, 94});
    const auto chest = add("chest", "spine_03", hips, {0, 0, 130});
    add("head", "head", chest, {0, 0, 160});
    for (const std::string side : {"l", "r"}) {
        const double sign = side == "l" ? 1 : -1;
        const auto shoulder = add(side + "_shoulder", "upperarm_" + side, chest, {10*sign, 0, 138});
        const auto elbow = add(side + "_elbow", "lowerarm_" + side, shoulder, {27*sign, 0, 138});
        add(side + "_hand", "hand_" + side, elbow, {44*sign, 0, 138});
        const auto thigh = add(side + "_thigh", "thigh_" + side, hips, {8*sign, 0, 89});
        const auto knee = add(side + "_knee", "calf_" + side, thigh, {8*sign, 0, 46});
        add(side + "_foot", "foot_" + side, knee, {8*sign, 0, 3});
    }
    auto palette = json::array();
    for (std::size_t n = 1; n <= bones.size(); ++n) palette.push_back(n);
    return {
        {"schema", 1}, {"scale", 1}, {"directory", "IAS00000001"}, {"bones", bones},
        {"palettes", json::array({palette})}, {"render_count", bones.size()},
        {"units", {{"body", {{"directory", "IAS00000002"}, {"palette", 1}, {"slots", json::array()}}}}},
        {"chosen", {{"body", "body"}}}
    };
}

void run() {
    MockGame game;
    Catalog catalog;
    const auto skin = catalog.path / "IASPal_IAS00000001";
    std::filesystem::create_directories(skin);
    std::ofstream(skin / "avatar.json") << descriptor(game);
    Session session(game, catalog.path);
    session.tick();
    check(session.model().mode == Mode::Original, "bound before the player settled");
    game.frame.seconds = 2;
    session.tick();
    if (session.model().mode != Mode::Worn && !game.errors.empty()) {
        throw std::runtime_error(game.errors.back());
    }
    check(session.model().mode == Mode::Worn, "did not auto-equip");
    check(game.visible.at(10) && game.written > 0 && game.hidden.at(3) && game.tickOption == 0, "incomplete equip");

    game.frame.seconds = 3;
    game.frame.mounted = true;
    game.frame.controlled = 6;
    game.hidden[3] = false;
    game.visible[10] = false;
    game.laterHair = true;
    session.tick();
    check(game.visible.at(10) && game.hidden.at(3) && game.hidden.at(5), "mount transition lost wardrobe");

    session.action({Command::Preview, 0, 1, {}, {}});
    check(session.model().mode == Mode::Preview && game.visible.at(11), "preview was not applied");
    check(!game.hidden.at(3) && game.hidden.at(4) && !game.hidden.at(5) && game.tickOption == 2, "original visibility was not restored");
    session.action({Command::Preview, 0, 1, {}, {}});
    session.tick();
    check(game.visible.empty() && session.model().mode == Mode::Original, "explicit removal auto-equipped again");

    game.failCreation = true;
    session.action({Command::Apply, 0, 1, {}, {}});
    check(game.visible.empty() && session.model().mode == Mode::Original && !game.hidden.at(3), "failed load left player hidden");
    check(game.errors.size() == 1, "failed load was not reported");
    game.failCreation = false;
    session.action({Command::Apply, 0, 1, {}, {}});
    check(session.model().mode == Mode::Worn && game.visible.at(12), "single retry failed");
    session.shutdown();
    check(game.visible.empty() && !game.hidden.at(3) && game.tickOption == 2, "shutdown did not restore original player");
}

} // namespace

int main() {
    try {
        run();
        std::cout << "PASS native session lifecycle\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
