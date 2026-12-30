#pragma once

#include "secondary_value.hpp"

namespace ias::game::secondary {

void installConstraintKernels(Context &context);
void updateAnimatedEdge(Context &context, Value row, Value joint, Value parent, Value target);

} // namespace ias::game::secondary
