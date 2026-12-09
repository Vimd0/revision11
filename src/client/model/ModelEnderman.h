#pragma once

#include "client/model/ModelBiped.h"

namespace RevisionEngine
{

// every part rebuilt at the enderman's -14 offset and elongated boxes.
// setRotationAngles halves the limb swing, clamps it to +-0.4 radians and
// applies the carrying/attacking arm poses.
class ModelEnderman : public ModelBiped
{
public:
    bool isCarrying;
    bool isAttacking;

    ModelEnderman();

    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

