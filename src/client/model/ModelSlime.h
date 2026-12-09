#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// the two-pass slime render. The constructor argument is the texture V
// offset: 0 builds the translucent outer shell box only, any value > 0
// rebuilds the body one step smaller plus the eye/mouth detail boxes.
// RenderSlime pairs a ModelSlime(16) main model with a ModelSlime(0) render pass model.
class ModelSlime : public ModelBase
{
public:
    explicit ModelSlime(int i);

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

    ModelRenderer* slimeBodies;
    ModelRenderer* slimeRightEye; // null for the outer-shell (i == 0) model
    ModelRenderer* slimeLeftEye;
    ModelRenderer* slimeMouth;
};

} // namespace RevisionEngine

