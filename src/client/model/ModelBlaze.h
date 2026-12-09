#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// cube (field_40322_b) surrounded by twelve small rods (field_40323_a)
// arranged in three orbiting rings whose heights bob over time in setRotationAngles.
class ModelBlaze : public ModelBase
{
public:
    ModelBlaze();

    int func_40321_a();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

private:
    ModelRenderer* field_40323_a[12];
    ModelRenderer* field_40322_b;
};

} // namespace RevisionEngine

