#pragma once

struct lua_State;

namespace ias::game {
void installSamplingKernels(lua_State* lua);
}
