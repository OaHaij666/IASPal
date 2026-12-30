#pragma once

#include "secondary_value.hpp"
#include "../solver.h"

namespace ias::game::secondary {

void installGarmentKernels(Context &context);
void installTailKernels(Context &context);
void installComponentKernels(Context &context);

double pushContactEdge(Context &context, Value first, Value second, double t, Vec normal,
                       double depth, bool moveParent);

} // namespace ias::game::secondary
