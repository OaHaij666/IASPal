#include "wardrobe.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace iaspal::game {
namespace {

using Json = nlohmann::json;

std::string lowerHexDirectory(const std::string& directory)
{
    static constexpr std::string_view hex{"0123456789abcdef"};
    if (directory.size() != 11 || directory.compare(0, 3, "IAS") != 0 ||
        directory.find_first_not_of(hex, 3) != std::string::npos) {
        throw std::invalid_argument("Invalid IASPal skin directory");
    }
    return directory;
}

std::string objectName(const Json& name)
{
    static constexpr std::string_view characters{
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_"};
    auto value = name.get<std::string>();
    if (value.empty() || value.find_first_not_of(characters) != std::string::npos) {
        throw std::invalid_argument("Invalid asset name");
    }
    return value;
}

std::string assetPath(const std::string& directory, const std::string& name)
{
    return "/Game/" + directory + "/" + name + "." + name;
}

std::string materialParent(const std::string& kind)
{
    static const std::map<std::string, std::string> paths{
        {"cloth", "/Game/Pal/Model/Character/Player/Outfit/SK_Player_Female_Outfit_Cloth001/v01/MI_Player_Female_Outfit_Cloth001_v01_M01"},
        {"emissive", "/Game/Pal/Model/Character/NPC/SK_NPC_Male_Reward_Paldex/MI_NPC_Male_Reward_Paldex_Glasses"},
        {"masked", "/Game/Others/Legendary_Forge/Materials/Master_materials/Master/M_Master_Props"},
        {"glass", "/Game/Pal/Material/Character/Common/MI_PalLitJewel"},
        {"flow", "/Game/Pal/Effect/Material/M_Cloud"}
    };
    const std::string& path = paths.at(kind);
    return path + "." + path.substr(path.find_last_of('/') + 1);
}

MaterialBinding material(const Json& row, const Json& effect, const std::string& directory, const std::string& kind)
{
    using Color = std::array<double, 4>;
    MaterialBinding result{materialParent(kind), {}};
    auto texture = [&](const char* parameter, const Json& name) {
        if (!name.is_null()) {
            result.parameters.push_back({parameter, assetPath(directory, objectName(name))});
        }
    };
    auto scalar = [&](const char* parameter, double value) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument("Non-finite material parameter");
        }
        result.parameters.push_back({parameter, value});
    };
    auto color = [&](const char* parameter, const Json& rgb, double opacity) {
        if (!std::isfinite(opacity)) {
            throw std::invalid_argument("Non-finite material opacity");
        }
        result.parameters.push_back({parameter, Color{
            rgb.at(0).get<double>(), rgb.at(1).get<double>(), rgb.at(2).get<double>(), opacity}});
    };

    if (const auto efs = effect.find("efs"); efs != effect.end() && efs->value("role", "") == "Face") {
        result.parentPath = "/Game/IASPalEFS/M_Face.M_Face";
        result.needsHeadFrame = true;
        texture("Base", row.at(0));
        texture("NormalMap", row.at(1));
        texture("MaterialProperties", row.at(2));
        scalar("HasNormal", efs->value("has_normal", false) ? 1 : 0);
        const auto alpha = effect.value("mask", Json());
        texture("AlphaMap", alpha);
        scalar("HasAlpha", alpha.is_null() ? 0 : 1);
        const auto& maps = efs->at("maps");
        texture("FaceSDF", maps.at("FaceSDF"));
        if (const auto mask = maps.find("FaceMask"); mask != maps.end() && !mask->is_null()) {
            texture("FaceMask", *mask);
            scalar("HasFaceMask", 1);
        }
        scalar("MaskedProperties", kind == "masked" ? 1 : 0);
        return result;
    }

    if (kind == "flow") {
        const auto noise = effect.value("noise", Json());
        const auto opacity = effect.at("opacity").get<double>();
        texture("MainTex", noise);
        const auto noise2 = effect.value("noise2", Json());
        texture("NoiseTex", noise2.is_null() ? noise : noise2);
        color("Color1", effect.at("tint"), opacity);
        color("Color2", effect.at("tint2"), opacity);
        color("FresnelColor", effect.at("tint2"), opacity);
        scalar("ScrollingU_MainTex", effect.at("speed").at(0).get<double>());
        scalar("ScrollingV_MainTex", effect.at("speed").at(1).get<double>());
        scalar("ScrollingU_NoiseTex", effect.at("speed2").at(0).get<double>());
        scalar("ScrollingV_NoiseTex", effect.at("speed2").at(1).get<double>());
        scalar("MainAlpha", opacity);
        scalar("NoiseAlpha", 1);
        scalar("RGBMax", 3);
        scalar("RGBMin", 1);
        scalar("LightRadius", 100000);
        return result;
    }
    if (kind == "masked") {
        texture("Color", row.at(0));
        texture("Normal", row.at(1));
        texture("AORM", row.at(2));
        texture("Opacity_Mask", effect.value("mask", Json()));
        texture("Emissive", effect.value("emission", Json()));
        // The three s characters are the actual cooked parameter name.
        scalar("Emisssive_intensity", effect.value("strength", 0.0));
        return result;
    }

    texture("Base Texture", row.at(0));
    texture("Normal Map", row.at(1));
    texture("MetallicRoughnessOcclusionSpecularTexture", row.at(2));
    result.parameters.push_back({"BaseColor", Color{1, 1, 1, 1}});
    scalar("Roughness Add", .05);
    scalar("Occlusion Add", 0);
    if (kind == "glass") {
        scalar("Jewel Opacity", effect.at("opacity").get<double>());
        scalar("Jewel Refraction", 1.03);
        scalar("Jewel Refract Color Rate", 0);
        texture("Transparency Mask", effect.value("alpha", Json()));
    }
    if (const auto emission = effect.find("emission"); emission != effect.end() && !emission->is_null()) {
        texture("Emissive Texture", *emission);
        scalar("Emissive Texture Intensity", effect.value("strength", 0.0));
    }
    return result;
}

ComponentPlan component(const std::string& id, const Json& unit, std::size_t palettes)
{
    const auto directory = lowerHexDirectory(unit.at("directory").get<std::string>());
    const auto textures = lowerHexDirectory(unit.value("textures", directory));
    ComponentPlan plan{id, assetPath(directory, "SK_Grid"), {}, {}};
    if (palettes) {
        const auto palette = unit.at("palette").get<int>();
        if (palette < 1 || static_cast<std::size_t>(palette) > palettes) {
            throw std::invalid_argument("Invalid bone palette for unit " + id);
        }
        // Keep the descriptor's one-based palette IDs.
        plan.palette = palette;
    }

    const auto& slots = unit.at("slots");
    if (!slots.is_array()) {
        throw std::invalid_argument("Invalid material slots for unit " + id);
    }
    plan.materials.reserve(slots.size());
    for (std::size_t i = 0; i < slots.size(); ++i) {
        const auto& row = slots[i];
        const auto empty = Json::object();
        const auto& fx = row.size() > 3 && row[3].is_object() ? row[3] : empty;
        auto kind = fx.value("kind", std::string("cloth"));
        if (kind != "emissive" && kind != "masked" && kind != "glass" && kind != "flow") {
            kind = "cloth";
        }
        auto fallback = material(row, empty, textures, "cloth");
        auto binding = kind == "cloth" && !fx.contains("efs") ? fallback : material(row, fx, textures, kind);
        plan.materials.push_back({i, std::move(binding), std::move(fallback)});
    }
    return plan;
}

std::set<std::string> actualIds(const Skin& skin)
{
    std::set<std::string> ids;
    for (const auto& route : skin.chosen) {
        if (route.second != "hidden") {
            ids.insert(route.second);
        }
    }
    return ids;
}

std::optional<std::size_t> optionIndex(const VariantGroup& group, const Routes& chosen)
{
    std::optional<std::size_t> first;
    for (std::size_t i = 0; i < group.options.size(); ++i) {
        const auto& option = group.options[i];
        const auto matching = std::all_of(option.routes.begin(), option.routes.end(), [&](const auto& route) {
            const auto selected = chosen.find(route.first);
            return selected != chosen.end() && selected->second == route.second;
        });
        if (matching) {
            if (group.id != "equipment" || option.id == group.activeId) {
                return i;
            }
            if (!first) {
                first = i;
            }
        }
    }
    return first;
}

std::size_t cycle(std::size_t index, int step, std::size_t count)
{
    const auto size = static_cast<long long>(count);
    return static_cast<std::size_t>((static_cast<long long>(index) + step % size + size) % size);
}

void applyOption(Skin& skin, VariantGroup& group, const Variant& option)
{
    group.activeId = option.id;
    for (const auto& route : option.routes) {
        skin.chosen.insert_or_assign(route.first, route.second);
    }
}

std::string utf8Path(const std::filesystem::path& path)
{
    const auto text = path.u8string();
    return {reinterpret_cast<const char*>(text.data()), text.size()};
}

Json readDescriptor(const std::filesystem::path& path)
{
    std::ifstream input(path, std::ios::binary);
    if (!input.is_open()) {
        throw std::invalid_argument("Cannot open avatar.json");
    }
    return Json::parse(input);
}

bool hasValue(const Action& action)
{
    return action.value && std::isfinite(*action.value);
}

} // namespace

Skin::Skin(Json source)
    : descriptor(std::move(source)),
      directory(lowerHexDirectory(descriptor.at("directory").get<std::string>())),
      name(descriptor.value("skin", Json::object()).value("name", directory)),
      chosen(descriptor.value("chosen", Routes{})), face(descriptor)
{
    if (descriptor.value("schema", 0) != 1) {
        throw std::invalid_argument("Unsupported IASPal descriptor schema");
    }
    if (name.empty()) {
        name = directory;
    }

    const auto palettes = descriptor.value("palettes", Json::array()).size();
    const auto units = descriptor.find("units");
    if (units == descriptor.end()) {
        componentPlans.emplace(directory, component(directory, descriptor, palettes));
    } else {
        if (!units->is_object() || units->empty()) {
            throw std::invalid_argument("Expected a nonempty mesh unit map");
        }
        for (const auto& [id, unit] : units->items()) {
            componentPlans.emplace(id, component(id, unit, palettes));
        }
    }
    sharedMeshes = descriptor.value("shared_meshes", std::map<std::string, std::string>{});
    followers = descriptor.value("followers", std::map<std::string, std::vector<std::string>>{});
    for (const auto& [id, target] : sharedMeshes) {
        if (!componentPlans.count(id) || !componentPlans.count(target)) {
            throw std::invalid_argument("Unknown shared mesh " + id);
        }
    }
    for (const auto& [id, targets] : followers) {
        for (const auto& target : targets) {
            if (!componentPlans.count(target)) {
                throw std::invalid_argument("Unknown follower " + target + " for " + id);
            }
        }
    }
    const auto checkRoutes = [&](const Routes& routes) {
        for (const auto& route : routes) {
            if (route.second != "hidden" && !componentPlans.count(route.second)) {
                throw std::invalid_argument("Unknown selected mesh " + route.second);
            }
        }
    };
    checkRoutes(chosen);
    for (const auto& row : descriptor.value("options", Json::array())) {
        VariantGroup group;
        group.id = row.at("id").get<std::string>();
        group.label = row.value("label", group.id);
        group.defaultId = row.value("default", std::string{});
        group.activeId = row.value("active", group.defaultId);
        for (const auto& option : row.at("options")) {
            const auto id = option.at("id").get<std::string>();
            auto routes = option.value("routes", Routes{});
            checkRoutes(routes);
            group.options.push_back({id, option.value("label", id), std::move(routes)});
        }
        groups.push_back(std::move(group));
    }
    for (const auto& profile : descriptor.value("profiles", Json::array())) {
        const auto fid = profile.find("fid");
        if (fid == profile.end() || fid->is_null()) {
            hasGlobalPhysics = true;
        } else {
            profileIds.insert(fid->get<std::string>());
        }
    }
    face.select(actualIds(*this));
}

const Skin* Wardrobe::current() const noexcept
{
    return index_ < skins_.size() ? &skins_[index_] : nullptr;
}

Skin* Wardrobe::current() noexcept
{
    return index_ < skins_.size() ? &skins_[index_] : nullptr;
}

std::vector<std::string> Wardrobe::discover(const std::filesystem::path& modsRoot)
{
    static constexpr std::string_view prefix{"IASPal_"};
    std::vector<std::string> errors;
    std::vector<Skin> found;
    const auto directory = current() ? current()->directory : std::string{};
    std::error_code ec;
    std::filesystem::directory_iterator iter(modsRoot, ec);
    while (!ec && iter != std::filesystem::directory_iterator()) {
        const auto folder = utf8Path(iter->path().filename());
        if (folder.compare(0, prefix.size(), prefix) == 0) {
            try {
                const auto path = iter->path() / "avatar.json";
                if (std::filesystem::is_directory(iter->symlink_status()) &&
                    std::filesystem::is_regular_file(std::filesystem::symlink_status(path))) {
                    const auto id = lowerHexDirectory(folder.substr(prefix.size()));
                    const auto old = std::find_if(skins_.begin(), skins_.end(), [&](const auto& skin) {
                        return skin.directory == id;
                    });
                    if (old == skins_.end()) {
                        auto skin = Skin(readDescriptor(path));
                        if (skin.directory != id) {
                            throw std::invalid_argument("Descriptor directory differs from its folder");
                        }
                        found.push_back(std::move(skin));
                    } else {
                        // Preserve in-session options even when discovery order changes.
                        found.push_back(*old);
                    }
                }
            } catch (const std::exception& ex) {
                errors.push_back(folder + ": " + ex.what());
            }
        }
        iter.increment(ec);
    }
    if (ec) {
        errors.push_back(utf8Path(modsRoot) + ": " + ec.message());
        return errors;
    }
    std::sort(found.begin(), found.end(), [](const auto& left, const auto& right) {
        return left.name == right.name ? left.directory < right.directory : left.name < right.name;
    });
    skins_ = std::move(found);
    const auto row = std::find_if(skins_.begin(), skins_.end(), [&](const auto& skin) {
        return skin.directory == directory;
    });
    index_ = row == skins_.end() ? 0 : static_cast<std::size_t>(row - skins_.begin());
    return errors;
}

Selection Wardrobe::selection() const
{
    Selection result;
    const auto* skin = current();
    if (!skin) {
        return result;
    }
    result.chosenIds = actualIds(*skin);
    if (!skin->descriptor.contains("units")) {
        result.renderIds.insert(skin->directory);
        return result;
    }
    for (const auto& id : result.chosenIds) {
        const auto mesh = skin->sharedMeshes.find(id);
        result.renderIds.insert(mesh == skin->sharedMeshes.end() ? id : mesh->second);
        if (const auto extra = skin->followers.find(id); extra != skin->followers.end()) {
            result.renderIds.insert(extra->second.begin(), extra->second.end());
        }
    }
    return result;
}

std::vector<const ComponentPlan*> Wardrobe::components() const
{
    std::vector<const ComponentPlan*> result;
    const auto* skin = current();
    for (const auto& id : selection().renderIds) {
        result.push_back(&skin->componentPlans.at(id));
    }
    return result;
}

WardrobeModel Wardrobe::model() const
{
    WardrobeModel result;
    result.total = skins_.size();
    result.mode = mode_;
    result.compensation = compensation_;
    const auto* skin = current();
    if (!skin) {
        return result;
    }
    result.index = index_ + 1;
    result.name = skin->name;
    if (std::any_of(skins_.begin(), skins_.end(), [&](const auto& other) {
            return &other != skin && other.name == skin->name;
        })) {
        result.name += " · " + skin->directory.substr(skin->directory.size() - 4);
    }
    for (const auto& group : skin->groups) {
        const auto idx = optionIndex(group, skin->chosen);
        result.groups.push_back({group.label, idx ? group.options[*idx].label : "自定义"});
    }
    result.face = skin->face.rows();
    result.physicsAmplitude = static_cast<int>(std::lround(skin->physicsAmplitude * 100));
    if (mode_ != Mode::Original) {
        const auto visible = selection();
        result.sim = skin->hasGlobalPhysics || std::any_of(visible.renderIds.begin(), visible.renderIds.end(),
            [&](const auto& id) { return skin->profileIds.count(id) != 0; });
        result.physics = result.sim && skin->physicsEnabled;
    }
    return result;
}

Change Wardrobe::applyAutomatically()
{
    if (!current() || !automatic_) {
        return {};
    }
    automatic_ = false;
    mode_ = Mode::Worn;
    Change change;
    change.recreate = true;
    return change;
}

Change Wardrobe::dispatch(const Action& action)
{
    Change change;
    auto* skin = current();
    if (!skin) {
        return change;
    }

    switch (action.command) {
    case Command::PreviousSkin:
    case Command::NextSkin:
        if (skins_.size() > 1) {
            const auto step = action.command == Command::PreviousSkin ? -1 : 1;
            index_ = cycle(index_, step, skins_.size());
            change.recreate = mode_ != Mode::Original;
            change.firstPage = true;
        }
        break;
    case Command::Option:
        if (action.group < skin->groups.size()) {
            auto& group = skin->groups[action.group];
            if (!group.options.empty()) {
                const auto i = cycle(optionIndex(group, skin->chosen).value_or(0), action.step, group.options.size());
                applyOption(*skin, group, group.options[i]);
                skin->face.select(actualIds(*skin));
                change.selection = change.pose = mode_ != Mode::Original;
            }
        }
        break;
    case Command::ResetOptions:
        for (auto& group : skin->groups) {
            const auto row = std::find_if(group.options.begin(), group.options.end(), [&](const auto& option) {
                return option.id == group.defaultId;
            });
            if (row != group.options.end()) {
                applyOption(*skin, group, *row);
            }
        }
        skin->face.select(actualIds(*skin));
        change.selection = change.pose = mode_ != Mode::Original;
        change.firstPage = true;
        break;
    case Command::Apply:
    case Command::Preview: {
        const auto requested = action.command == Command::Apply ? Mode::Worn : Mode::Preview;
        mode_ = mode_ == requested ? Mode::Original : requested;
        automatic_ = false;
        change.recreate = true;
        break;
    }
    case Command::Compensation:
        compensation_ = !compensation_;
        change.pose = change.resetMotion = mode_ != Mode::Original;
        break;
    case Command::Physics:
        if (model().sim) {
            skin->physicsEnabled = !skin->physicsEnabled;
            change.pose = change.resetMotion = true;
        }
        break;
    case Command::PhysicsAmplitudeSet:
        if (model().sim) {
            skin->physicsAmplitude = std::clamp(hasValue(action) ? *action.value : 65.0, 0.0, 300.0) / 100;
            change.pose = mode_ != Mode::Original;
        }
        break;
    case Command::FaceSet:
        change.pose = skin->face.action("faceSet", action.key, hasValue(action) ? action.value : std::nullopt)
            && mode_ != Mode::Original;
        break;
    case Command::FaceOption:
        change.pose = skin->face.action("faceOption", action.key, action.step)
            && mode_ != Mode::Original;
        break;
    case Command::FaceReset:
        change.pose = skin->face.action("faceReset") && mode_ != Mode::Original;
        break;
    }

    return change;
}

} // namespace iaspal::game
