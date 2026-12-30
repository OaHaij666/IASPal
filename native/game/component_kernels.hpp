#pragma once

struct lua_State;

namespace ias::game {
void installComponentKernels(lua_State* lua);
}
