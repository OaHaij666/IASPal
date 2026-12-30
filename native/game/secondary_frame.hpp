#pragma once

namespace ias::game::secondary {

struct LiveClock {
    double steps;
    double remainder;
    double ratio;
};

struct ContactClock {
    double steps;
    double remainder;
    bool nearTick;
    bool borrowed;
};

LiveClock liveClock(double remainder, double dt, double fixed);
ContactClock contactClock(double carry, double dt, double fixed, bool guarded, bool priorNear);

class Context;
void installFrameKernels(Context &ctx);

} // namespace ias::game::secondary
