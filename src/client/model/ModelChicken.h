#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class ModelRenderer;

// horizontal body box, two legs and two wings with the flap pose.
class ModelChicken : public ModelBase
{
public:
    ModelRenderer* head;
    ModelRenderer* body;
    ModelRenderer* rightLeg;
    ModelRenderer* leftLeg;
    ModelRenderer* rightWing;
    ModelRenderer* leftWing;
    ModelRenderer* bill;
    ModelRenderer* chin;

    ModelChicken();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

