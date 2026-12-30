#include "engine.hpp"
#include "session.hpp"
#include "ue_game.hpp"
#include "window.hpp"

#include <DynamicOutput/DynamicOutput.hpp>
#include <Mod/CppUserModBase.hpp>
#include <UE4SSProgram.hpp>
#include <Unreal/Hooks/Hooks.hpp>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <optional>

namespace iaspal::game {
namespace {
namespace Hooks = RC::Unreal::Hook;

constexpr std::array keys{
    RC::Input::Key::F4, RC::Input::Key::F5, RC::Input::Key::F7, RC::Input::Key::F8,
    RC::Input::Key::F9, RC::Input::Key::F10, RC::Input::Key::F11
};

void write_log(std::string_view message) {
    try {
        RC::Output::send(STR("[IASPal] {}\n"), widen(message));
    } catch (const std::exception&) {
        OutputDebugStringW(L"[IASPal] Could not write to the UE4SS log.\n");
    }
}

class Mod final : public RC::CppUserModBase {
public:
    Mod() : game_(engine_, write_log), window_(engine_) {
        ModName = STR("IASPal");
        ModVersion = STR("1.0.0");
        ModDescription = STR("IASPal wardrobe and pose runtime");
    }

    void on_unreal_init() override {
        try {
            const auto mods = std::filesystem::path(RC::UE4SSProgram::get_program().get_mods_directory());
            if (mods.empty()) throw std::runtime_error("UE4SS has no active Mods directory");
            if (std::filesystem::exists(mods / "IASPal" / "Scripts" / "main.lua")) {
                game_.log("Native manager is disabled while the legacy IASPal Scripts/main.lua is present.");
                return;
            }
            session_.emplace(game_, mods);
            // Match the legacy Lua frame callback. Writing before the engine
            // tick lets poseable components refresh their transforms this frame.
            tick_ = Hooks::RegisterEngineTickPreCallback(
                [this](auto&, RC::Unreal::UEngine*, float, bool) {
                    if (on_game_thread()) tick();
                },
                {false, false, STR("IASPal"), STR("WardrobeTick")});
            if (tick_ == Hooks::ERROR_ID) throw std::runtime_error("Could not register the UE4SS game-thread tick");
            for (std::size_t i = 0; i < keys.size(); ++i) {
                register_keydown_event(keys[i], [this, i] {
                    pendingKeys_.fetch_or(1u << i, std::memory_order_relaxed);
                });
            }
            game_.log("Native wardrobe ready. F4 opens the wardrobe.");
        } catch (const std::exception& error) {
            game_.log(error.what());
        }
    }

    ~Mod() override {
        if (tick_ == Hooks::ERROR_ID) return;
        {
            std::unique_lock lock(mutex_);
            stopping_ = true;
            if (on_game_thread()) stop();
            else stopped_.wait_for(lock, std::chrono::milliseconds(250), [&] { return cleaned_; });
        }
        Hooks::UnregisterCallback(tick_);
        std::lock_guard lock(mutex_);
        if (!cleaned_) {
            window_.abandon();
            session_->abandon();
        }
    }

private:
    void stop() {
        try { window_.close(); } catch (...) {}
        session_->shutdown();
        cleaned_ = true;
        stopped_.notify_all();
    }

    void refresh(const WardrobeModel& model, bool firstPage = false) {
        window_.refresh(model, firstPage);
        shownMode_ = model.mode;
    }

    void action(const Action& input) {
        const auto change = session_->action(input);
        if (window_.visible()) refresh(session_->model(), change.firstPage);
    }

    void key(std::size_t index) {
        if (index == 0) {
            if (window_.visible()) window_.close();
            else if (auto* controller = game_.object(session_->controller())) {
                const auto model = session_->model();
                if (window_.open(controller, model)) shownMode_ = model.mode;
            }
            return;
        }
        static const std::array<Command, 6> commands{
            Command::Physics, Command::NextSkin, Command::Preview, Command::Apply,
            Command::Compensation, Command::Option
        };
        if (session_->controller()) action(Action{commands[index - 1], 0, 1, {}, {}});
    }

    void tick() {
        std::lock_guard lock(mutex_);
        if (stopping_) {
            if (!cleaned_) stop();
            return;
        }
        try {
            session_->tick();
            if (window_.visible()) {
                if (!session_->controller()) window_.close();
                else {
                    if (shownMode_ != session_->applied_mode()) refresh(session_->model());
                    if (auto input = window_.tick()) action(*input);
                }
            }
            const auto pressed = pendingKeys_.exchange(0, std::memory_order_relaxed);
            for (std::size_t i = 0; i < keys.size(); ++i) {
                if (pressed & (1u << i)) key(i);
            }
        } catch (const std::exception& error) {
            game_.log(error.what());
            try { window_.close(); } catch (...) {}
        }
    }

    Engine engine_;
    UnrealGame game_;
    Window window_;
    std::optional<Session> session_;
    Hooks::GlobalCallbackId tick_{Hooks::ERROR_ID};
    std::atomic<unsigned> pendingKeys_{};
    std::mutex mutex_;
    std::condition_variable stopped_;
    bool stopping_{}, cleaned_{};
    Mode shownMode_{Mode::Original};
};

} // namespace
} // namespace iaspal::game

extern "C" __declspec(dllexport) RC::CppUserModBase* start_mod() {
    return new iaspal::game::Mod;
}

extern "C" __declspec(dllexport) void uninstall_mod(RC::CppUserModBase* mod) {
    delete mod;
}

extern "C" __declspec(dllexport) unsigned iaspal_runtime_abi() {
    return 2;
}
