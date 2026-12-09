#include "client/Timer.h"

#include <chrono>

namespace RevisionEngine::util
{

namespace
{

std::int64_t nowMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

std::int64_t nowMicros()
{
    return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

} // namespace

Timer::Timer(float ticksPerSecond) : elapsedTicks(0), renderPartialTicks(0.0f), timerSpeed(1.0f), elapsedPartialTicks(0.0f), ticksPerSecond(ticksPerSecond), lastHRTime(static_cast<double>(nowMicros()) / 1000.0), lastSyncSysClock(nowMillis()), lastSyncHRClock(nowMicros()), field_28132_i(0LL), timeSyncAdjustment(0.001)
{
}

void Timer::updateTimer()
{
    const std::int64_t now = nowMillis();
    const std::int64_t sysDelta = now - lastSyncSysClock;
    const std::int64_t hr = nowMicros();
    const double d = static_cast<double>(hr) / 1000.0;
    if (sysDelta > 1000LL || sysDelta < 0LL)
    {
        lastHRTime = d;
    }
    else
    {
        field_28132_i += sysDelta;
        if (field_28132_i > 1000LL)
        {
            const std::int64_t hrDelta = hr - lastSyncHRClock;
            const double d2 = static_cast<double>(field_28132_i) / static_cast<double>(hrDelta);
            timeSyncAdjustment += (d2 - timeSyncAdjustment) * 0.20000000298023224;
            lastSyncHRClock = hr;
            field_28132_i = 0LL;
        }
        if (field_28132_i < 0LL)
        {
            lastSyncHRClock = hr;
        }
    }
    lastSyncSysClock = now;
    double d1 = (d - lastHRTime) * timeSyncAdjustment;
    lastHRTime = d;
    if (d1 < 0.0)
    {
        d1 = 0.0;
    }
    if (d1 > 1.0)
    {
        d1 = 1.0;
    }
    elapsedPartialTicks += static_cast<float>(d1 * static_cast<double>(timerSpeed) * static_cast<double>(ticksPerSecond));
    elapsedTicks = static_cast<int>(elapsedPartialTicks);
    elapsedPartialTicks -= static_cast<float>(elapsedTicks);
    if (elapsedTicks > 10)
    {
        elapsedTicks = 10;
    }
    renderPartialTicks = elapsedPartialTicks;
}

} // namespace RevisionEngine::util

