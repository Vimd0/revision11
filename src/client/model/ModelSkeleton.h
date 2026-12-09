#pragma once

#include "client/model/ModelZombie.h"

namespace RevisionEngine
{

// with its four limbs rebuilt as thin 2x12x2 sticks. Pocket forces the
// aimed-bow arm pose every frame; the Java pipelines keep the zombie arms.
class ModelSkeleton : public ModelZombie
{
public:
    ModelSkeleton();

    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

