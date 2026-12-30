#pragma once

struct lua_State;

namespace ias::game {

// Register the ordinary solver's two-pass bar projection.
void installBarKernels(lua_State* lua);

} // namespace ias::game
