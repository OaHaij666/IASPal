#pragma once

#include "../solver.h"

#include <memory>
#include <nlohmann/json_fwd.hpp>

namespace ias::game {

// Bind a descriptor to the independent point solver. Coupled, swept,
// shared and garment-driven programs require the full IAS solver.
std::unique_ptr<Solver> bindPointDefinition(const nlohmann::json &definition, const nlohmann::json &parents);

} // namespace ias::game
