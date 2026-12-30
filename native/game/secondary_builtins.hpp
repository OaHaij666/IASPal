#pragma once

#include "secondary_value.hpp"

namespace ias::game::secondary {

void installBuiltins(Context &context);
Value concatenate(Context &context, Value first, Value second);

} // namespace ias::game::secondary
