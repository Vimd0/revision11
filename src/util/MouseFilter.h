#pragma once

namespace RevisionEngine::util
{

class MouseFilter
{
public:
    MouseFilter() = default;

    float smooth(float delta, float smoothing);

private:
    float field_22388_a = 0.0f;
    float field_22387_b = 0.0f;
    float field_22389_c = 0.0f;
};

} // namespace RevisionEngine::util
