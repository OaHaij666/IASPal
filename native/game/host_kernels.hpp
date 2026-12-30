#pragma once

#include "../solver.h"

#include <cstddef>

struct lua_State;

namespace ias::game {

struct HostFrame {
    int ticks = 0;
    unsigned resets = 0;
    Poses written;

    struct Input {
        const Poses* poses = nullptr;
        const std::vector<std::size_t>* ids = nullptr;
    };

    // Both vectors must outlive the next call to the bound step. This avoids
    // reading animated parent transforms back from the Lua input table.
    void setInput(const Poses& poses, const std::vector<std::size_t>& ids) noexcept;
    Input takeInput() noexcept;

private:
    Input input_;
};

void installHostKernels(lua_State* lua);

// The bound state's step closure owns this frame. Its address stays stable
// while the caller retains the state. Returns null for a Lua-only profile.
HostFrame* hostFrame(lua_State* lua, int state);

} // namespace ias::game
