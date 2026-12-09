#pragma once

#include "client/model/ModelBiped.h"

namespace RevisionEngine
{

// with the classic arms-stretched-forward zombie pose applied on top of
// the biped swing animation in setRotationAngles.
class ModelZombie : public ModelBiped
{
public:
    ModelZombie();

    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

