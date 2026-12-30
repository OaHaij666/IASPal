#pragma once

struct lua_State;

namespace ias::game {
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
void installClockKernels(lua_State* lua);
}
