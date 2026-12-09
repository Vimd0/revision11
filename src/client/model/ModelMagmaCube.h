#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class EntityLiving;
class ModelRenderer;

// segments (field_40345_a) around a floating 4x4x4 core (field_40344_b).
// setLivingAnimations spreads the segments vertically off the entity's squish interpolation.
class ModelMagmaCube : public ModelBase
{
public:
    ModelMagmaCube();

    int func_40343_a(); // constant 5 in origianl

    void setLivingAnimations(EntityLiving* entityliving, float f, float f1, float f2) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;

    ModelRenderer* field_40345_a[8]; // the eight shell segments
    ModelRenderer* field_40344_b;    // the inner core box
};

} // namespace RevisionEngine

