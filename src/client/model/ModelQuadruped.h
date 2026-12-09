#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class ModelRenderer;

// Head, body and four legs shared by the pig, cow and sheep models.
class ModelQuadruped : public ModelBase
{
public:
    ModelRenderer* head;
    ModelRenderer* body;
    ModelRenderer* leg1;
    ModelRenderer* leg2;
    ModelRenderer* leg3;
    ModelRenderer* leg4;

    ModelQuadruped(int i, float f);

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

protected:
    float field_40331_g;
    float field_40332_n;
};

} // namespace RevisionEngine

