#pragma once

#include "client/model/ModelBiped.h"

namespace RevisionEngine
{

// Enderman model with elongated limbs and a lowered body offset.
// It halves and clamps the limb swing and applies the carrying and attacking poses.
class ModelEnderman : public ModelBiped
{
public:
    bool isCarrying;
    bool isAttacking;

    ModelEnderman();

    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

