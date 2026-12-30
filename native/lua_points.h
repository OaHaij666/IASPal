#pragma once

#include "solver.h"
#include <memory>

struct lua_State;

namespace ias {

// Use the same validated definition and point solver as the legacy Lua host.
std::unique_ptr<Solver> bindLuaPointSolver(lua_State *L, int definition);

} // namespace ias
