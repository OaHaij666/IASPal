#pragma once

#include "wardrobe.hpp"

#include <memory>
#include <optional>
#include <string_view>
#include <variant>
#include <vector>

namespace RC::Unreal {
class UObject;
}

namespace iaspal::game {

class Engine;

struct WidgetRect {
    double x, y, width, height;
};

struct WidgetColor {
    double red, green, blue, alpha{1};
};

enum class TextAlign { Left, Center, Right };

class WindowSurface {
public:
    using Object = RC::Unreal::UObject;

    virtual ~WindowSurface() = default;
    virtual void create(Object* controller) = 0;
    virtual void show() = 0;
    virtual void close() = 0;
    virtual bool active() = 0;
    virtual void clear(double width, double height) = 0;
    virtual Object* fill(WidgetRect rect, WidgetColor color) = 0;
    virtual void text(WidgetRect rect, std::string_view text, int size,
                      WidgetColor color, TextAlign alignment) = 0;
    virtual Object* hit_target(WidgetRect rect) = 0;
    virtual bool checked(Object* hit) = 0;
    virtual void clear_check(Object* hit) = 0;
    virtual bool hovered(Object* hit) = 0;
    virtual void tint(Object* fill, WidgetColor color) = 0;
};

class Window {
public:
    using Object = WindowSurface::Object;

    explicit Window(Engine& engine);
    explicit Window(std::unique_ptr<WindowSurface> surface);
    ~Window();
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool open(Object* controller, const WardrobeModel& model);
    void close();
    void abandon() noexcept { visible_ = false; controls_.clear(); }
    bool visible() const noexcept { return visible_; }
    void refresh(const WardrobeModel& model, bool firstPage = false);
    std::optional<Action> tick();

private:
    enum class Navigation { Close, Outfits, Expressions, PreviousPage, NextPage };
    using Input = std::variant<Navigation, Action>;

    struct Control {
        Object* hit;
        Object* background;
        Input input;
        WidgetColor color;
        bool hovered{};
    };

    void render();
    void button(std::string_view text, WidgetRect rect, std::optional<Input> input,
                WidgetColor background, WidgetColor color, int size = 16);
    void physics_amplitude_slider(WidgetRect rect);
    void face_slider(WidgetRect rect, const FaceRow& row);
    void option_row(WidgetRect rect, const WardrobeRow& row,
                    Action previous, Action current, Action next);

    std::unique_ptr<WindowSurface> surface_;
    WardrobeModel model_;
    std::vector<Control> controls_;
    std::size_t page_{}, pages_{1};
    bool visible_{}, expressions_{};
};

} // namespace iaspal::game
