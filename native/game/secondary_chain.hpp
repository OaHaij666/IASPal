#pragma once

namespace ias {
struct Vec;
}

namespace ias::game::secondary {

class Context;
class Value;

void installChainKernels(Context& context);
Vec fitOrientedPosition(Context& context, Value joint, Value axis, Vec point, Vec parent, Vec reference, double span);

} // namespace ias::game::secondary
