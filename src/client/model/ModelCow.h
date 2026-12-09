#pragma once

#include "client/model/ModelQuadruped.h"

namespace RevisionEngine
{

// Java: horns and udders are extra boxes attached to the head and body renderers.
class ModelCow : public ModelQuadruped
{
public:
    ModelCow();
};

// Beta 1.7.3: horns and udders are separate renderers with their own
// rotation points, and the horns copy the head's pitch/yaw each frame.
class ModelCowBeta : public ModelQuadruped
{
public:
    explicit ModelCowBeta(bool flipRump = true);

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

private:
    ModelRenderer* udders;
    ModelRenderer* horn1;
    ModelRenderer* horn2;
    bool flipRump;
};

} // namespace RevisionEngine

