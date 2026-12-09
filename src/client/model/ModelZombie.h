#pragma once

#include "client/model/ModelBiped.h"

namespace RevisionEngine
{

// Zombie model that adds the arms-forward pose to the biped animation.
class ModelZombie : public ModelBiped
{
public:
    ModelZombie();

    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

