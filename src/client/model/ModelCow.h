#pragma once

#include "client/model/ModelQuadruped.h"

namespace RevisionEngine
{

// Cow model that adds horns and udders to the quadruped body.
class ModelCow : public ModelQuadruped
{
public:
    ModelCow();
};

// Beta 1.7.3 cow model with separate horn and udder renderers.
// The horns copy the head angles each frame.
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

