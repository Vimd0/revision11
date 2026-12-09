#include "client/MouseFilter.h"

namespace RevisionEngine::util
{

float MouseFilter::smooth(float delta, float smoothing)
{
    field_22388_a += delta;
    float f = (field_22388_a - field_22387_b) * smoothing;
    field_22389_c = field_22389_c + (f - field_22389_c) * 0.5f;
    if (f > 0.0f && f > field_22389_c || f < 0.0f && f < field_22389_c)
    {
        f = field_22389_c;
    }
    field_22387_b += f;
    return f;
}

void MouseFilter::reset()
{
    field_22388_a = 0.0f;
    field_22387_b = 0.0f;
    field_22389_c = 0.0f;
}

} // namespace RevisionEngine::util
