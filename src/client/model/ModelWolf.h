#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class EntityLiving;
class ModelRenderer;

// set with the sitting pose, tail wag, wet-dog shake angles and the
// shaking brightness tint applied in setLivingAnimations.
class ModelWolf : public ModelBase
{
public:
    ModelRenderer* wolfHeadMain;
    ModelRenderer* wolfBody;
    ModelRenderer* wolfLeg1;
    ModelRenderer* wolfLeg2;
    ModelRenderer* wolfLeg3;
    ModelRenderer* wolfLeg4;
    ModelRenderer* wolfTail;
    ModelRenderer* wolfMane;

    ModelWolf();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setLivingAnimations(EntityLiving* entityliving, float f, float f1, float f2) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

