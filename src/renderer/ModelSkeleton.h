#pragma once

#include "renderer/ModelZombie.h"

namespace RevisionEngine
{

// with its four limbs rebuilt as thin 2x12x2 sticks, and the aimed-bow
// arm pose forced on every frame via aimedBow = true.
class ModelSkeleton : public ModelZombie
{
public:
    ModelSkeleton();

    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

