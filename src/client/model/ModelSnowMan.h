#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// Snow golem model with body, head and arms.
class ModelSnowMan : public ModelBase
{
public:
    ModelRenderer* field_40306_a;
    ModelRenderer* field_40304_b;
    ModelRenderer* field_40305_c;
    ModelRenderer* field_40302_d;
    ModelRenderer* field_40303_e;

    ModelSnowMan();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine
