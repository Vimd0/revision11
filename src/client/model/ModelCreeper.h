#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// Creeper model with head, body and four short legs. The headwear part exists but is never drawn.
class ModelCreeper : public ModelBase
{
public:
    ModelRenderer* head;
    ModelRenderer* unusedCreeperHeadwear;
    ModelRenderer* body;
    ModelRenderer* leg1;
    ModelRenderer* leg2;
    ModelRenderer* leg3;
    ModelRenderer* leg4;

    ModelCreeper();
    explicit ModelCreeper(float f);

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

