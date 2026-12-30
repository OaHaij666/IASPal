#pragma once

#include "../solver.h"

struct lua_State;

namespace ias::game {

void installChainKernels(lua_State* lua);
Vec fitOrientedPosition(lua_State* lua, int joint, int axis, Vec point, Vec parent, Vec reference, double length);

} // namespace ias::game
