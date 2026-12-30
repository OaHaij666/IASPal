#pragma once

struct lua_State;

namespace ias::game {
void installInterpolationKernels(lua_State* lua);
}
