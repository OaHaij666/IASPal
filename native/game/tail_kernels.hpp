#pragma once

struct lua_State;

namespace ias { struct Vec; }
namespace ias::game {
double pushContactEdge(lua_State* lua, int first, int second, double t, Vec normal, double depth, bool moveParent);
void installTailKernels(lua_State* lua);
}
