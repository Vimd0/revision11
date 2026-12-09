#pragma once

namespace RevisionEngine::util
{

// Smooths mouse movement to damp small camera jitter.
class MouseFilter
{
public:
    MouseFilter() = default;

    float smooth(float delta, float smoothing);

    // Drop the accumulated smoothing state, e.g. after the smooth camera is
    // re-enabled, so the first frame does not replay the last measured speed.
    void reset();

private:
    float field_22388_a = 0.0f;
    float field_22387_b = 0.0f;
    float field_22389_c = 0.0f;
};

} // namespace RevisionEngine::util
