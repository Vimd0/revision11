#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// Humanoid model with head, body, arms and legs, plus cloak, held-item and sneak poses.
class ModelBiped : public ModelBase
{
public:
    ModelRenderer* bipedHead;
    ModelRenderer* bipedHeadwear;
    ModelRenderer* bipedBody;
    ModelRenderer* bipedRightArm;
    ModelRenderer* bipedLeftArm;
    ModelRenderer* bipedRightLeg;
    ModelRenderer* bipedLeftLeg;
    ModelRenderer* bipedEars;
    ModelRenderer* bipedCloak;
    int heldItemLeft;
    int heldItemRight;
    bool isSneak;
    bool aimedBow;
    bool eating;
    float eating_t;
    float eating_swing;

    ModelBiped();
    explicit ModelBiped(float f);
    ModelBiped(float f, float f1);

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
    void renderEars(float f);
    void renderCloak(float f);
};

} // namespace RevisionEngine

