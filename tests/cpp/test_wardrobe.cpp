#include "../../native/game/wardrobe.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {

using namespace iaspal::game;
using Json = nlohmann::json;

void expect(bool result, const char* message)
{
    if (!result) {
        throw std::runtime_error(message);
    }
}

struct TempCatalog {
    std::filesystem::path root = std::filesystem::temp_directory_path() / (
        "iaspal-wardrobe-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));

    ~TempCatalog()
    {
        std::error_code ec;
        std::filesystem::remove_all(root, ec);
    }

    void add(const std::string& id, const Json& descriptor)
    {
        const auto location = root / ("IASPal_" + id);
        std::filesystem::create_directories(location);
        std::ofstream out(location / "avatar.json");
        out << descriptor;
        expect(out.good(), "could not save descriptor");
    }
};

Json variant(const char* id, const char* part, const char* fid)
{
    return Json{{"id", id}, {"routes", {{part, fid}}}};
}

Json descriptor(const char* id)
{
    const auto cloth = Json::array({"T_B1", "T_N2", "T_M3"});
    const auto effects = Json::array({
        cloth,
        {"T_B1", "T_N2", "T_M3", Json{
            {"kind", "masked"}, {"mask", "T_M4"}, {"emission", "T_B5"}, {"strength", 3}
        }},
        {"T_B1", "T_N2", "T_M3", Json{
            {"kind", "glass"}, {"alpha", "T_M6"}, {"opacity", .6}
        }},
        {"T_B1", "T_N2", "T_M3", Json{
            {"kind", "flow"}, {"noise", "T_A7"}, {"opacity", .8},
            {"tint", {1, 0, 0}}, {"tint2", {0, 0, 1}}, {"speed", {0, .2}}, {"speed2", {0, -.3}}
        }}
    });
    const auto common = Json{{"directory", "IAS00000101"}, {"textures", id}, {"palette", 1}, {"slots", effects}};
    const auto follower = Json{{"directory", "IAS00000102"}, {"palette", 2}, {"slots", Json::array({cloth})}};
    const auto face = Json{
        {"channels", Json::array({
            Json{{"id", "eyes"}, {"name", "eyes_closed"}, {"default", 0}, {"min", 0}, {"max", 1}},
            Json{{"id", "smile"}, {"name", "smile"}, {"default", 0}, {"min", 0}, {"max", 1}}
        })},
        {"units", {{"physicalBody", {"eyes", "smile"}}, {"alternativeBody", {"smile"}}}},
        {"automatic", true}, {"blink", "eyes"}
    };
    return Json{
        {"schema", 1}, {"directory", id}, {"skin", {{"name", "Same Skin"}}},
        {"palettes", {{1}, {1}}},
        {"units", {{"physicalBody", common}, {"alternativeBody", common}, {"gloves", follower}}},
        {"shared_meshes", {{"alternativeBody", "physicalBody"}}},
        {"followers", {{"physicalBody", {"gloves"}}}},
        {"profiles", Json::array({Json{{"fid", "physicalBody"}}})},
        {"chosen", {{"body", "physicalBody"}, {"accessory", "hidden"}}},
        {"options", Json::array({
            Json{{"id", "equipment"}, {"label", "Armor"}, {"default", "A"}, {"options", Json::array({
                variant("A", "body", "physicalBody"), variant("B", "body", "physicalBody"),
                variant("C", "body", "alternativeBody")})}},
            Json{{"id", "accessory"}, {"default", "Off"}, {"options", Json::array({
                variant("Off", "accessory", "hidden"), variant("On", "accessory", "gloves")})}}
        })},
        {"expressions", face}
    };
}

const ParameterValue& parameter(const MaterialBinding& binding, const std::string& name)
{
    const auto p = std::find_if(binding.parameters.begin(), binding.parameters.end(),
        [&name](const auto& entry) { return entry.name == name; });
    expect(p != binding.parameters.end(), "missing material parameter");
    return p->value;
}

void materialTest(const Wardrobe& wardrobe)
{
    const auto plans = wardrobe.components();
    expect(plans.size() == 2, "follower mesh not included");
    const auto& glove = *plans.at(0);
    const auto& body = *plans.at(1);
    expect(glove.id == "gloves" && glove.palette == 2, "glove palette");
    expect(body.meshPath == "/Game/IAS00000101/SK_Grid.SK_Grid" && body.palette == 1, "body asset or palette");
    const auto& mats = body.materials;
    expect(mats.size() == 4 && mats[0].slot == 0 && mats[3].slot == 3, "material slot indexing");
    expect(std::get<std::string>(parameter(mats[0].binding, "Base Texture")) == "/Game/IAS00000001/T_B1.T_B1",
        "shared texture folder");
    expect(std::get<double>(parameter(mats[1].binding, "Emisssive_intensity")) == 3,
        "masked emission parameter");
    expect(std::get<std::string>(parameter(mats[1].binding, "Opacity_Mask")) == "/Game/IAS00000001/T_M4.T_M4",
        "masked opacity parameter");
    expect(std::get<double>(parameter(mats[2].binding, "Jewel Opacity")) == .6, "glass opacity");
    expect(std::get<double>(parameter(mats[3].binding, "ScrollingV_MainTex")) == .2, "flow speed");
    expect(std::get<double>(parameter(mats[3].binding, "ScrollingV_NoiseTex")) == -.3, "secondary flow speed");
    expect(std::get<std::string>(parameter(mats[3].binding, "NoiseTex")) ==
        std::get<std::string>(parameter(mats[3].binding, "MainTex")), "secondary noise fallback");
    expect(std::get<std::array<double, 4>>(parameter(mats[3].binding, "Color2"))[2] == 1, "flow color");
    expect(mats[3].clothFallback.parentPath == mats[0].binding.parentPath, "fallback parent");
    expect(std::get<std::string>(parameter(mats[3].clothFallback, "Base Texture")) ==
        "/Game/IAS00000001/T_B1.T_B1", "fallback texture");
}

void run()
{
    TempCatalog mods;
    mods.add("IAS00000002", descriptor("IAS00000002"));
    mods.add("IAS00000001", descriptor("IAS00000001"));
    mods.add("IAS00000004", descriptor("IAS00000003")); // Incorrect directory.
    std::filesystem::create_directories(mods.root / "IASPal_IAS00000005" / "Scripts");
    Wardrobe wardrobe;
    expect(wardrobe.discover(mods.root).size() == 1, "bad descriptor must be skipped");
    const auto model = wardrobe.model();
    expect(model.total == 2 && model.index == 1 && model.name == "Same Skin · 0001", "catalog order and duplicate names");
    expect(model.mode == Mode::Original && !model.sim, "initial mode");
    materialTest(wardrobe);
    expect(wardrobe.applyAutomatically().recreate && wardrobe.mode() == Mode::Worn, "initial equip");
    expect(!wardrobe.applyAutomatically().recreate && wardrobe.model().sim, "automatic equip or simulation status");
    expect(wardrobe.dispatch({Command::Option, 0, 1, {}, {}}).selection, "variant update");
    expect(wardrobe.model().groups[0].value == "B", "equipment aliases keep distinct UI choices");
    wardrobe.dispatch({Command::Option, 0, 1, {}, {}});
    expect(wardrobe.selection().chosenIds == std::set<std::string>{"alternativeBody"}, "wrong semantic selection");
    expect(wardrobe.selection().renderIds == std::set<std::string>{"physicalBody"}, "wrong shared mesh selection");
    expect(wardrobe.model().face.size() == 1, "face rows must follow semantic variant rather than render mesh");
    wardrobe.dispatch({Command::PhysicsAmplitudeSet, 0, 1, -10, {}});
    expect(wardrobe.model().physicsAmplitude == 0, "physics amplitude minimum clamp");
    const auto amplitudeChange = wardrobe.dispatch({Command::PhysicsAmplitudeSet, 0, 1, 135, {}});
    expect(amplitudeChange.pose, "physics amplitude update must force a pose refresh");
    expect(wardrobe.model().physicsAmplitude == 135, "physics amplitude value below maximum should be preserved");
    wardrobe.dispatch({Command::PhysicsAmplitudeSet, 0, 1, 350, {}});
    expect(wardrobe.model().physicsAmplitude == 300, "physics amplitude slider clamp");
    wardrobe.dispatch({Command::Physics, 0, 1, {}, {}});
    expect(!wardrobe.model().physics, "physics toggle");
    expect(wardrobe.dispatch({Command::NextSkin, 0, 1, {}, {}}).recreate, "switch must destroy previous skin meshes");
    expect(wardrobe.model().physics && wardrobe.model().physicsAmplitude == 65, "do not leak per-skin settings");
    expect(wardrobe.dispatch({Command::PreviousSkin, 0, 1, {}, {}}).firstPage, "switch resets UI page");
    expect(wardrobe.model().physicsAmplitude == 300 && !wardrobe.model().physics &&
        wardrobe.model().groups[0].value == "C", "retain selections when switching");
    expect(wardrobe.discover(mods.root).size() == 1 && wardrobe.model().groups[0].value == "C", "discovery reset selection");
    wardrobe.dispatch({Command::ResetOptions, 0, 1, {}, {}});
    expect(wardrobe.model().groups[0].value == "A" && wardrobe.model().face.size() == 5, "reset default routes and face rows");
    wardrobe.dispatch({Command::Preview, 0, 1, {}, {}});
    expect(wardrobe.mode() == Mode::Preview, "preview");
    wardrobe.dispatch({Command::Preview, 0, 1, {}, {}});
    expect(wardrobe.mode() == Mode::Original && !wardrobe.automatic(), "manual removal may not autoequip");
}

} // namespace

int main(int argc, char** argv)
{
    try {
        run();
        for (int i = 1; i < argc; ++i) {
            iaspal::game::Wardrobe wardrobe;
            const auto problems = wardrobe.discover(argv[i]);
            if (!problems.empty()) {
                throw std::runtime_error(problems.front());
            }
            const auto model = wardrobe.model();
            expect(model.total != 0, "could not find any native descriptors");
            for (std::size_t skin = 0; skin < model.total; ++skin) {
                const auto plans = wardrobe.components();
                expect(!plans.empty(), "sample skin has no visible component");
                const auto details = wardrobe.model();
                std::cout << details.name << ": " << plans.size() << " visible components, "
                          << details.groups.size() << " options, " << details.face.size() << " face controls\n";
                wardrobe.dispatch({iaspal::game::Command::NextSkin, 0, 1, {}, {}});
            }
        }
        std::cout << "PASS native wardrobe discovery, per-skin selection, asset plans, materials, and modes\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
