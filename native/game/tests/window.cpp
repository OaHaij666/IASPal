#include "../window.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace iaspal::game;

namespace {
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

class TestSurface final : public WindowSurface {
public:
    void create(Object*) override { opened = true; }
    void show() override {
        if (failShow) throw std::runtime_error("viewport rejected");
    }
    void close() override { opened = false; }
    bool active() override { return opened && hasPlayer; }
    void clear(double width, double height) override {
        require(width == 650 && height > 400, "unexpected layout dimensions");
        hits.clear();
        fills.clear();
        labels.clear();
    }
    Object* fill(WidgetRect rect, WidgetColor) override {
        fills.push_back({rect});
        return reinterpret_cast<Object*>(&fills.back());
    }
    void text(WidgetRect, std::string_view text, int, WidgetColor, TextAlign) override {
        labels.emplace_back(text);
    }
    Object* hit_target(WidgetRect rect) override {
        hits.push_back({rect});
        return reinterpret_cast<Object*>(&hits.back());
    }
    bool checked(Object* hit) override { return item(hit).checked; }
    void clear_check(Object* hit) override { item(hit).checked = false; }
    bool hovered(Object* hit) override { return item(hit).hovered; }
    void tint(Object*, WidgetColor) override { ++tints; }

    bool has_label(std::string_view expected) const {
        return std::find(labels.begin(), labels.end(), expected) != labels.end();
    }
    void press(double x, double y) {
        auto& control = at(x, y);
        control.checked = true;
        control.hovered = true;
    }

    bool opened{}, hasPlayer{true}, failShow{};
    int tints{};

private:
    struct Item {
        WidgetRect rect;
        bool checked{}, hovered{};
    };
    static Item& item(Object* handle) { return *reinterpret_cast<Item*>(handle); }
    Item& at(double x, double y) {
        auto it = std::find_if(hits.begin(), hits.end(), [&](const Item& item) {
            const auto& rect = item.rect;
            return x >= rect.x && x < rect.x + rect.width && y >= rect.y && y < rect.y + rect.height;
        });
        if (it == hits.end()) throw std::runtime_error("missing hit area");
        return *it;
    }

    std::deque<Item> hits;
    std::deque<Item> fills;
    std::vector<std::string> labels;
};
} // namespace

int main() {
    auto owner = std::make_unique<TestSurface>();
    auto& surface = *owner;
    Window window(std::move(owner));
    auto* player = reinterpret_cast<Window::Object*>(&surface);
    WardrobeModel model;
    require(!window.open(player, model), "empty catalog should prevent opening");
    model.index = 1;
    model.total = 2;
    model.name = "两套皮肤";
    model.sim = model.physics = true;
    for (int i = 1; i <= 7; ++i)
        model.groups.push_back({std::to_string(i) + "号差分", "选项"});
    model.face = {{"微笑", "50%", "smile", .5}, {"自动眨眼", "开", "blink", std::nullopt}};
    surface.failShow = true;
    try {
        window.open(player, model);
        throw std::logic_error("failed open succeeded");
    } catch (const std::runtime_error&) {
        require(!window.visible() && !surface.opened, "failed open left widgets behind");
    }
    surface.failShow = false;
    require(window.open(player, model), "open failed");
    require(surface.has_label("两套皮肤") && surface.has_label("1号差分")
        && !surface.has_label("7号差分"), "first page incorrect");
    surface.press(590, 170);
    require(!window.tick(), "page command leaked into wardrobe");
    require(!surface.has_label("1号差分") && surface.has_label("7号差分"), "second page incorrect");
    surface.press(345, 222);
    auto action = window.tick();
    require(action && action->command == Command::Option && action->group == 6 && action->step == -1,
        "option should target seventh group");
    require(!window.tick() && surface.tints == 1, "checked state must clear and hover must update");
    surface.press(177, 175);
    require(!window.tick() && surface.has_label("微笑") && !surface.has_label("7号差分"),
        "expression tab should show face controls");
    surface.press(345 + 13 * 16, 218);
    action = window.tick();
    require(action && action->command == Command::FaceSet && action->key == "smile"
        && action->value && std::abs(*action->value - .8) < .001, "face slider action incorrect");
    require(surface.has_label("物理幅度 65%"), "physics amplitude label missing");
    surface.press(330, 370);
    action = window.tick();
    require(action && action->command == Command::PhysicsAmplitudeSet && action->value == 0,
        "physics amplitude slider minimum unreachable");
    surface.press(474, 370);
    action = window.tick();
    require(action && action->command == Command::PhysicsAmplitudeSet && action->value == 300,
        "physics amplitude slider maximum unreachable");
    surface.press(570, 32);
    require(!window.tick() && !window.visible() && !surface.opened, "close left widget active");

    window.open(player, model);
    surface.hasPlayer = false;
    require(!window.tick() && !window.visible() && !surface.opened, "lost player left cursor active");
}
