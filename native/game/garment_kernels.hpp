#pragma once

struct lua_State;

namespace ias::game {

// Register the native curve evaluator with the trusted embedded IAS solver.
void installGarmentKernels(lua_State* lua);

} // namespace ias::game
