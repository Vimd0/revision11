#pragma once

#include "client/model/ModelQuadruped.h"

namespace RevisionEngine
{

// Sheep body model that tilts the head down while the sheep grazes.
class ModelSheep2 : public ModelQuadruped
{
public:
    ModelSheep2();

    void setLivingAnimations(EntityLiving* entityliving, float f, float f1, float f2) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

private:
    float field_44017_o;
};

} // namespace RevisionEngine
