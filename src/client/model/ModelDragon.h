#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class EntityDragon;
class ModelRenderer;

// Ender dragon model with head, neck, wings, legs and tail parts.
class ModelDragon : public ModelBase
{
public:
    explicit ModelDragon(float f);

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
    void setLivingAnimations(EntityLiving* entityliving, float f, float f1, float f2) override;

private:
    float headPartYOffset(EntityDragon* dragon, int partIndex, double bodyY, double partY) const;

    ModelRenderer* head;
    ModelRenderer* neck;
    ModelRenderer* jaw;
    ModelRenderer* body;
    ModelRenderer* rearLeg;
    ModelRenderer* frontLeg;
    ModelRenderer* rearLegTip;
    ModelRenderer* frontLegTip;
    ModelRenderer* rearFoot;
    ModelRenderer* frontFoot;
    ModelRenderer* wing;
    ModelRenderer* wingTip;
    float field_40317_s;
};

} // namespace RevisionEngine
