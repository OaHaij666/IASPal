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
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <optional>

namespace iaspal::game {
namespace {
namespace Hooks = RC::Unreal::Hook;

constexpr std::array<int, 7> keys{VK_F4, VK_F5, VK_F7, VK_F8, VK_F9, VK_F10, VK_F11};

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
        ModVersion = STR("native-preview");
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
            tick_ = Hooks::RegisterEngineTickPostCallback(
                [this](auto&, RC::Unreal::UEngine*, float, bool) {
                    if (on_game_thread()) tick();
                },
                {false, false, STR("IASPal"), STR("WardrobeTick")});
            if (tick_ == Hooks::ERROR_ID) throw std::runtime_error("Could not register the UE4SS game-thread tick");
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
            DWORD foregroundProcess{};
            GetWindowThreadProcessId(GetForegroundWindow(), &foregroundProcess);
            const bool focused = foregroundProcess == GetCurrentProcessId();
            for (std::size_t i = 0; i < keys.size(); ++i) {
                const bool pressed = focused && (GetAsyncKeyState(keys[i]) & 0x8000) != 0;
                const bool edge = pressed && !down_[i];
                down_[i] = pressed;
                if (edge) key(i);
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
    std::array<bool, keys.size()> down_{};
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
