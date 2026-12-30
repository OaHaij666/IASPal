#include "window.hpp"
#include "engine.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <exception>
#include <memory>
#include <stdexcept>
#include <utility>

namespace iaspal::game {
namespace {

constexpr std::uint8_t visible = 0;
constexpr std::uint8_t hitTestInvisible = 3;
constexpr std::uint8_t selfHitTestInvisible = 4;
constexpr std::uint8_t clipToBounds = 1;
constexpr std::uint8_t checkBoxChecked = 1;
using Vec2 = std::array<double, 2>;

void linear_color(Args args, WidgetColor color) {
    args.set(L"R", color.red);
    args.set(L"G", color.green);
    args.set(L"B", color.blue);
    args.set(L"A", color.alpha);
}

class UnrealWindow final : public WindowSurface {
public:
    explicit UnrealWindow(Engine& engine) : engine_(engine) {}

    void create(Object* controller) override {
        if (!engine_.valid(controller))
            throw std::runtime_error("IASPal window needs a local player controller");
        pc_ = engine_.weak(controller);
        auto* library = engine_.find(L"/Script/UMG.Default__WidgetBlueprintLibrary");
        auto* layout = engine_.find(L"/Script/UMG.Default__WidgetLayoutLibrary");
        auto* windowClass = engine_.load(L"/Game/IASPalUI/WBP_IASPal.WBP_IASPal_C");
        if (!library || !layout || !windowClass)
            throw std::runtime_error("Could not load IASPalUI.pak and UMG libraries");
        library_ = engine_.weak(library);
        layout_ = engine_.weak(layout);
        auto* window = engine_.call<Object*>(library, L"Create", [&](Args& args) {
            args.set(L"WorldContextObject", controller);
            args.set(L"WidgetType", windowClass);
            args.set(L"OwningPlayer", controller);
        });
        if (!engine_.valid(window))
            throw std::runtime_error("Could not create WBP_IASPal");
        window_ = engine_.weak(window);
        auto* tree = engine_.get<Object*>(window, L"WidgetTree");
        if (!engine_.valid(tree))
            throw std::runtime_error("WBP_IASPal has no widget tree");
        tree_ = engine_.weak(tree);
        old_cursor_ = engine_.get<bool>(controller, L"bShowMouseCursor");

        auto* root = make(L"/Script/UMG.CanvasPanel");
        visibility(root, selfHitTestInvisible);
        engine_.set(tree, L"RootWidget", root);
        auto* canvas = make(L"/Script/UMG.CanvasPanel");
        visibility(canvas, selfHitTestInvisible);
        canvas_ = engine_.weak(canvas);
        outer_slot_ = engine_.weak(add(root, canvas));
    }

    void show() override {
        auto* window = window_.get();
        engine_.call<void>(window, L"AddToViewport", [](Args& args) {
            args.set(L"ZOrder", std::int32_t{200});
        });
        if (!engine_.call<bool>(window, L"IsInViewport"))
            throw std::runtime_error("IASPal window was rejected by the viewport");
        if (old_cursor_) return;

        owns_input_ = true;
        auto* controller = pc_.get();
        engine_.set(controller, L"bShowMouseCursor", true);
        engine_.call<void>(library_.get(), L"SetInputMode_GameAndUIEx", [&](Args& args) {
            args.set(L"PlayerController", controller);
            args.set(L"InWidgetToFocus", window);
            args.set(L"InMouseLockMode", std::uint8_t{0});
            args.set(L"bHideCursorDuringCapture", false);
            if (args.has(L"bFlushInput")) args.set(L"bFlushInput", true);
        });
    }

    void close() override {
        const auto window = std::exchange(window_, {});
        const auto controller = std::exchange(pc_, {});
        const auto library = std::exchange(library_, {});
        const bool restoreInput = std::exchange(owns_input_, false);
        tree_ = {};
        canvas_ = {};
        outer_slot_ = {};
        layout_ = {};
        std::exception_ptr removalError;
        if (auto* object = window.get()) {
            try {
                engine_.call<void>(object, L"RemoveFromParent");
            } catch (...) {
                removalError = std::current_exception();
            }
        }
        if (restoreInput) {
            if (auto* pc = controller.get()) {
                engine_.set(pc, L"bShowMouseCursor", old_cursor_);
                if (auto* lib = library.get()) {
                    engine_.call<void>(lib, L"SetInputMode_GameOnly", [&](Args& args) {
                        args.set(L"PlayerController", pc);
                        if (args.has(L"bFlushInput")) args.set(L"bFlushInput", true);
                    });
                }
            }
        }
        if (removalError) std::rethrow_exception(removalError);
    }

    bool active() override {
        auto* window = window_.get();
        auto* controller = pc_.get();
        return window && controller && engine_.valid(engine_.get<Object*>(controller, L"Pawn"))
            && engine_.call<bool>(window, L"IsInViewport");
    }

    void clear(double width, double height) override {
        auto* slot = outer_slot_.get();
        auto* canvas = canvas_.get();
        auto* controller = pc_.get();
        auto* layout = layout_.get();
        layer_ = 0;
        engine_.call<void>(canvas, L"ClearChildren");
        engine_.call<void>(slot, L"SetAnchors", [](Args& args) {
            auto anchors = args.member(L"InAnchors");
            anchors.set(L"Minimum", Vec2{.966, .50});
            anchors.set(L"Maximum", Vec2{.966, .50});
        });
        vector_call(slot, L"SetAlignment", L"InAlignment", {1, .5});
        vector_call(slot, L"SetPosition", L"InPosition", {0, 0});
        vector_call(slot, L"SetSize", L"InSize", {width, height});
        auto context = [controller](Args& args) { args.set(L"WorldContextObject", controller); };
        const auto viewport = engine_.call<Vec2>(layout, L"GetViewportSize", context);
        const auto dpi = engine_.call<double>(layout, L"GetViewportScale", context);
        double scale = 1;
        if (dpi > 0 && viewport[0] > 0 && viewport[1] > 0)
            scale = std::min({1.0, viewport[1] / (dpi * (height + 54)),
                              viewport[0] * .84 / (dpi * width)});
        vector_call(canvas, L"SetRenderTransformPivot", L"Pivot", {1, .5});
        vector_call(canvas, L"SetRenderScale", L"Scale", {scale, scale});
    }

    Object* fill(WidgetRect rect, WidgetColor color) override {
        auto* image = make(L"/Script/UMG.Image");
        tint(image, color);
        visibility(image, hitTestInvisible);
        place(image, rect);
        return image;
    }

    void text(WidgetRect rect, std::string_view text, int size,
              WidgetColor color, TextAlign alignment) override {
        auto* label = make(L"/Script/UMG.TextBlock");
        engine_.properties(label).member(L"Font").set(L"Size", std::int32_t(size));
        engine_.call<void>(label, L"SetColorAndOpacity", [&](Args& args) {
            auto slate = args.member(L"InColorAndOpacity");
            linear_color(slate.member(L"SpecifiedColor"), color);
            slate.set(L"ColorUseRule", std::uint8_t{0});
        });
        engine_.call<void>(label, L"SetJustification", [&](Args& args) {
            args.set(L"InJustification", static_cast<std::uint8_t>(alignment));
        });
        engine_.call<void>(label, L"SetClipping", [](Args& args) {
            args.set(L"InClipping", clipToBounds);
        });
        visibility(label, hitTestInvisible);
        const auto wide = widen(text);
        engine_.call<void>(label, L"SetText", [&](Args& args) {
            args.set(L"InText", std::wstring_view(wide));
        });
        place(label, rect);
    }

    Object* hit_target(WidgetRect rect) override {
        auto* button = make(L"/Script/UMG.CheckBox");
        auto* image = make(L"/Script/UMG.Image");
        visibility(image, hitTestInvisible);
        engine_.call<void>(button, L"SetContent", [&](Args& args) {
            args.set(L"Content", image);
        });
        engine_.call<void>(button, L"SetRenderOpacity", [](Args& args) {
            args.set(L"InOpacity", .001);
        });
        visibility(button, visible);
        place(button, rect);
        return button;
    }

    bool checked(Object* hit) override {
        // Native Slate toggles update UCheckBox::CheckedState in the click
        // callback. These checkboxes have no binding that could override it.
        // Read the reflected property to avoid one ProcessEvent per target.
        return engine_.get<std::uint8_t>(hit, L"CheckedState") == checkBoxChecked;
    }
    void clear_check(Object* hit) override {
        engine_.call<void>(hit, L"SetIsChecked", [](Args& args) {
            args.set(L"InIsChecked", false);
        });
    }
    bool hovered(Object* hit) override {
        return engine_.call<bool>(hit, L"IsHovered");
    }
    void tint(Object* image, WidgetColor color) override {
        engine_.call<void>(image, L"SetColorAndOpacity", [&](Args& args) {
            linear_color(args.member(L"InColorAndOpacity"), color);
        });
    }

private:
    Object* make(std::wstring_view classPath) {
        auto* widget = engine_.construct(engine_.find(classPath), tree_.get());
        if (!engine_.valid(widget))
            throw std::runtime_error("Could not construct " + narrow(classPath));
        return widget;
    }
    Object* add(Object* parent, Object* child) {
        auto* slot = engine_.call<Object*>(parent, L"AddChildToCanvas", [&](Args& args) {
            args.set(L"Content", child);
        });
        if (!engine_.valid(slot))
            throw std::runtime_error("Could not add IASPal widget to its canvas");
        return slot;
    }
    void place(Object* object, WidgetRect rect) {
        auto* slot = add(canvas_.get(), object);
        vector_call(slot, L"SetPosition", L"InPosition", {rect.x, rect.y});
        vector_call(slot, L"SetSize", L"InSize", {rect.width, rect.height});
        engine_.call<void>(slot, L"SetZOrder", [&](Args& args) {
            args.set(L"InZOrder", layer_++);
        });
    }
    void vector_call(Object* object, std::wstring_view method, std::wstring_view param, Vec2 value) {
        engine_.call<void>(object, method, [&](Args& args) { args.set(param, value); });
    }
    void visibility(Object* object, std::uint8_t value) {
        engine_.call<void>(object, L"SetVisibility", [&](Args& args) {
            args.set(L"InVisibility", value);
        });
    }
    Engine& engine_;
    WeakObject pc_, library_, layout_, window_, tree_, canvas_, outer_slot_;
    std::int32_t layer_{};
    bool old_cursor_{}, owns_input_{};
};
} // namespace

Window::Window(Engine& engine) : Window(std::make_unique<UnrealWindow>(engine)) {}

} // namespace iaspal::game
