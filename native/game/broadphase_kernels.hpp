#pragma once

struct lua_State;

namespace ias::game {
void installBroadphaseKernels(lua_State *lua);
void updateAnimatedEdge(lua_State *lua, int row, int joint, int parent, int target);
}
