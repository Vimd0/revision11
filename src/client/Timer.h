#pragma once

#include <cstdint>

namespace RevisionEngine::util
{

// Fixed-step tick timer with interpolation for rendering.
class Timer
{
public:
    explicit Timer(float ticksPerSecond);

    void updateTimer();

    int elapsedTicks;
    float renderPartialTicks;
    float timerSpeed;
    float elapsedPartialTicks;

private:
    float ticksPerSecond;
    double lastHRTime;
    std::int64_t lastSyncSysClock;
    std::int64_t lastSyncHRClock;
    std::int64_t field_28132_i;
    double timeSyncAdjustment;
};

} // namespace RevisionEngine::util
