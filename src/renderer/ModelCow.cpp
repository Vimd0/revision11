#include "renderer/ModelCow.h"

#include "renderer/ModelRenderer.h"

namespace RevisionEngine
{

ModelCow::ModelCow() : ModelQuadruped(12, 0.0f)
{
    head = new ModelRenderer(this, 0, 0);
    head->addBox(-4.0f, -4.0f, -6.0f, 8, 8, 6, 0.0f);
    head->setRotationPoint(0.0f, 4.0f, -8.0f);
    head->setTextureOffset(22, 0)->addBox(-5.0f, -5.0f, -4.0f, 1, 3, 1, 0.0f);
    head->setTextureOffset(22, 0)->addBox(4.0f, -5.0f, -4.0f, 1, 3, 1, 0.0f);
    body = new ModelRenderer(this, 18, 4);
    body->addBox(-6.0f, -10.0f, -7.0f, 12, 18, 10, 0.0f);
    body->setRotationPoint(0.0f, 5.0f, 2.0f);
    body->setTextureOffset(52, 0)->addBox(-2.0f, 2.0f, -8.0f, 4, 6, 1);
    leg1->rotationPointX--;
    leg2->rotationPointX++;
    leg1->rotationPointZ += 0.0f;
    leg2->rotationPointZ += 0.0f;
    leg3->rotationPointX--;
    leg4->rotationPointX++;
    leg3->rotationPointZ--;
    leg4->rotationPointZ--;
    field_40332_n += 2.0f;
}

} // namespace RevisionEngine

