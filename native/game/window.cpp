#include "window.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace iaspal::game {
namespace {
constexpr WidgetColor ink{.008, .018, .033, .97};
constexpr WidgetColor surface{.020, .048, .075};
constexpr WidgetColor control{.038, .094, .145};
constexpr WidgetColor teal{.10, .86, .78};
constexpr WidgetColor hover{.048, .34, .39};
constexpr WidgetColor white{.91, .97, 1};
constexpr WidgetColor dim{.46, .64, .75};
constexpr WidgetColor gold{1, .71, .26};
constexpr WidgetColor selected{.018, .125, .15};
constexpr std::size_t pageRows = 6;
constexpr double width = 650;

Action command(Command value) {
    return {value, 0, 1, std::nullopt, {}};
}

std::string toggle_text(const char* label, bool enabled) {
    return std::string(label) + (enabled ? " 开" : " 关");
}
} // namespace

Window::Window(std::unique_ptr<WindowSurface> surface) : surface_(std::move(surface)) {
    if (!surface_) throw std::invalid_argument("IASPal window requires a surface");
}

Window::~Window() {
    try {
        close();
    } catch (...) {
        // The game can shut down while a widget is still open.
    }
}

bool Window::open(Object* controller, const WardrobeModel& model) {
    if (visible_) return true;
    if (!controller || !model.total) return false;
    visible_ = true;
    page_ = 0;
    expressions_ = false;
    try {
        surface_->create(controller);
        refresh(model);
        surface_->show();
    } catch (...) {
        try {
            close();
        } catch (...) {
            // Preserve the original construction or display error.
        }
        throw;
    }
    return true;
}

void Window::close() {
    if (!visible_) return;
    visible_ = false;
    controls_.clear();
    surface_->close();
}

void Window::refresh(const WardrobeModel& model, bool firstPage) {
    if (!visible_) return;
    if (!model.total) return close();
    if (firstPage) page_ = 0;
    model_ = model;
    render();
}

void Window::button(std::string_view label, WidgetRect rect, std::optional<Input> input,
                    WidgetColor background, WidgetColor fg, int size) {
    auto* fill = surface_->fill(rect, background);
    if (!label.empty()) {
        surface_->text({rect.x + 2, rect.y + std::floor((rect.height - size * 1.67) / 2),
                        rect.width - 4, rect.height},
                       label, size, fg, TextAlign::Center);
    }
    if (input)
        controls_.push_back({surface_->hit_target(rect), fill, std::move(*input), background});
}

void Window::physics_amplitude_slider(WidgetRect rect) {
    constexpr int maximum = 300;
    constexpr int stepValue = 10;
    constexpr int steps = maximum / stepValue;
    surface_->text({rect.x, rect.y - 26, rect.width, 24},
                   "物理幅度 " + std::to_string(model_.physicsAmplitude) + "%", 14, teal, TextAlign::Left);
    surface_->fill({rect.x, rect.y + rect.height / 2 - 2, rect.width, 4}, control);
    const double stepWidth = (rect.width - 8) / static_cast<double>(steps);
    for (int step = 0; step <= steps; ++step) {
        const int value = step * stepValue;
        const double center = rect.x + 4 + step * stepWidth;
        const auto color = step == std::lround(model_.physicsAmplitude / double(stepValue)) ? teal : dim;
        auto* fill = surface_->fill({center - 1, rect.y + rect.height / 2 - 7, 2, 14}, color);
        const double left = step == 0 ? rect.x : center - stepWidth / 2;
        const double right = step == steps ? rect.x + rect.width : center + stepWidth / 2;
        Action action{Command::PhysicsAmplitudeSet, 0, 1, value, {}};
        controls_.push_back({surface_->hit_target({left, rect.y, right - left, rect.height}),
                             fill, std::move(action), color});
    }
}

void Window::face_slider(WidgetRect rect, const FaceRow& row) {
    surface_->text({38, rect.y + 14, 217, 42}, row.title, 15, white, TextAlign::Left);
    button(row.value, {260, rect.y + 8, 74, 41},
           Action{Command::FaceSet, 0, 1, std::nullopt, row.key}, control, teal, 14);
    const double position = std::clamp(row.fraction.value_or(0), 0.0, 1.0);
    const int active = static_cast<int>(std::lround(position * 20));
    for (int step = 0; step <= 20; ++step)
        button("", {344.0 + 13 * step, rect.y + 10, 12, 37},
               Action{Command::FaceSet, 0, 1, step / 20.0, row.key},
               active == step ? teal : control, white);
}

void Window::option_row(WidgetRect rect, const WardrobeRow& row,
                        Action previous, Action current, Action next) {
    surface_->text({38, rect.y + 14, 285, 42}, row.title, 16, white, TextAlign::Left);
    button("‹", {331, rect.y + 6, 44, 45}, std::move(previous), control, white, 21);
    button(row.value, {380, rect.y + 6, 188, 45}, std::move(current), selected, teal);
    button("›", {573, rect.y + 6, 44, 45}, std::move(next), control, white, 21);
}

void Window::render() {
    if (model_.face.empty()) expressions_ = false;
    const auto count = expressions_ ? model_.face.size() : model_.groups.size();
    pages_ = std::max<std::size_t>(1, (count + pageRows - 1) / pageRows);
    page_ = std::min(page_, pages_ - 1);
    const auto start = page_ * pageRows;
    const auto rows = std::min(pageRows, count - start);
    const double base = 204.0 + 65.0 * std::max<std::size_t>(rows, 1);
    const double height = base + 162;
    controls_.clear();
    surface_->clear(width, height);
    auto label = [this](std::string_view text, WidgetRect rect, int size,
                        WidgetColor color, TextAlign align = TextAlign::Left) {
        surface_->text(rect, text, size, color, align);
    };
    surface_->fill({0, 0, width, height}, ink);
    surface_->fill({0, 0, width, 4}, teal);
    surface_->fill({0, 4, width, 75}, surface);
    label("IAS", {26, 17, 74, 53}, 26, teal);
    label("幻化衣橱", {108, 20, 236, 51}, 23, white);
    const bool worn = model_.mode == Mode::Worn;
    const bool preview = model_.mode == Mode::Preview;
    label(preview ? "并排预览" : worn ? "已应用" : "原角色",
          {352, 28, 182, 42}, 15, gold, TextAlign::Right);
    button("关闭  F4", {552, 19, 81, 42}, Navigation::Close, control, white, 13);
    label("皮肤  " + std::to_string(model_.index) + " / " + std::to_string(model_.total),
          {28, 104, 151, 44}, 16, dim);
    const bool many = model_.total > 1;
    const auto previous = many ? std::optional<Input>(command(Command::PreviousSkin)) : std::nullopt;
    const auto next = many ? std::optional<Input>(command(Command::NextSkin)) : std::nullopt;
    button("‹", {176, 92, 46, 50}, previous, many ? control : surface,
           many ? white : dim, 23);
    button(model_.name, {227, 92, 339, 50}, next, surface, white, 19);
    button("›", {571, 92, 46, 50}, next, many ? control : surface,
           many ? white : dim, 23);
    surface_->fill({26, 157, width - 52, 1}, control);
    if (model_.face.empty()) {
        label("外观差分", {28, 168, 220, 36}, 15, teal);
    } else {
        button("外观差分", {26, 163, 116, 34}, Navigation::Outfits, surface,
               expressions_ ? dim : teal, 14);
        button("表情", {150, 163, 96, 34}, Navigation::Expressions, surface,
               expressions_ ? teal : dim, 14);
    }
    if (pages_ > 1) {
        button("‹", {458, 164, 38, 33}, Navigation::PreviousPage, control, white);
        label(std::to_string(page_ + 1) + " / " + std::to_string(pages_),
              {500, 169, 70, 33}, 14, dim, TextAlign::Center);
        button("›", {578, 164, 38, 33}, Navigation::NextPage, control, white);
    } else {
        label(expressions_ ? "点击数值恢复默认" : "点击选项即可切换",
              {275, 169, 341, 36}, 14, dim, TextAlign::Right);
    }
    if (!rows) label("此皮肤没有可切换的差分", {29, 218, 550, 48}, 17, dim);
    for (std::size_t index = start; index < start + rows; ++index) {
        const WidgetRect rect{22, 204.0 + 65.0 * (index - start), width - 44, 57};
        surface_->fill(rect, surface);
        if (!expressions_) {
            Action action{Command::Option, index, 1, std::nullopt, {}};
            Action previousOption = action;
            previousOption.step = -1;
            option_row(rect, model_.groups[index], previousOption, action, action);
            continue;
        }
        const auto& row = model_.face[index];
        if (row.fraction) {
            face_slider(rect, row);
            continue;
        }
        Action action{Command::FaceOption, 0, 1, std::nullopt, row.key};
        Action previousOption = action, currentOption = action;
        previousOption.step = -1;
        currentOption.step = 0;
        option_row(rect, {row.title, row.value}, previousOption, currentOption, action);
    }
    surface_->fill({26, base + 8, width - 52, 1}, control);
    button(toggle_text("动作补偿", model_.compensation), {25, base + 24, 145, 45},
           command(Command::Compensation), control, model_.compensation ? teal : dim, 14);
    button(model_.sim ? toggle_text("骨骼物理", model_.physics) : "骨骼物理 —",
           {177, base + 24, 145, 45},
           model_.sim ? std::optional<Input>(command(Command::Physics)) : std::nullopt,
           control, model_.physics ? teal : dim, 14);
    if (model_.sim)
        physics_amplitude_slider({329, base + 30, 147, 38});
    else
        button("物理幅度 —", {329, base + 24, 147, 45}, std::nullopt, control, dim, 14);
    button(expressions_ ? "重置表情" : "重置差分", {483, base + 24, 140, 45},
           command(expressions_ ? Command::FaceReset : Command::ResetOptions), control, white, 14);
    button(preview ? "退出预览" : "并排预览", {25, base + 84, 220, 54},
           command(Command::Preview), surface, white, 17);
    button(worn ? "恢复原角色" : "应用当前皮肤", {254, base + 84, 369, 54},
           command(Command::Apply), teal, ink, 18);
}

std::optional<Action> Window::tick() {
    if (!visible_) return std::nullopt;
    if (!surface_->active()) {
        close();
        return std::nullopt;
    }
    for (auto& control : controls_) {
        if (surface_->checked(control.hit)) {
            if (const auto* action = std::get_if<Action>(&control.input)) {
                surface_->clear_check(control.hit);
                return *action;
            }
            const auto navigation = std::get<Navigation>(control.input);
            if (navigation == Navigation::Close) {
                close();
                return std::nullopt;
            }
            if (navigation == Navigation::PreviousPage)
                page_ = (page_ + pages_ - 1) % pages_;
            else if (navigation == Navigation::NextPage)
                page_ = (page_ + 1) % pages_;
            else {
                expressions_ = navigation == Navigation::Expressions;
                page_ = 0;
            }
            render();
            return std::nullopt;
        }
        const bool hovered = surface_->hovered(control.hit);
        if (hovered != control.hovered) {
            surface_->tint(control.background, hovered ? hover : control.color);
            control.hovered = hovered;
        }
    }
    return std::nullopt;
}

} // namespace iaspal::game
