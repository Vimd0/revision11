#include "client/model/ModelCreeper.h"

#include "world/entity/Entity.h"
#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

ModelCreeper::ModelCreeper(float f)
{
    const int i = 4;
    head = new ModelRenderer(this, 0, 0);
    head->addBox(-4.0f, -8.0f, -4.0f, 8, 8, 8, f);
    head->setRotationPoint(0.0f, static_cast<float>(i), 0.0f);
    unusedCreeperHeadwear = new ModelRenderer(this, 32, 0);
    unusedCreeperHeadwear->addBox(-4.0f, -8.0f, -4.0f, 8, 8, 8, f + 0.5f);
    unusedCreeperHeadwear->setRotationPoint(0.0f, static_cast<float>(i), 0.0f);
    body = new ModelRenderer(this, 16, 16);
    body->addBox(-4.0f, 0.0f, -2.0f, 8, 12, 4, f);
    body->setRotationPoint(0.0f, static_cast<float>(i), 0.0f);
    leg1 = new ModelRenderer(this, 0, 16);
    leg1->addBox(-2.0f, 0.0f, -2.0f, 4, 6, 4, f);
    leg1->setRotationPoint(-2.0f, static_cast<float>(12 + i), 4.0f);
    leg2 = new ModelRenderer(this, 0, 16);
    leg2->addBox(-2.0f, 0.0f, -2.0f, 4, 6, 4, f);
    leg2->setRotationPoint(2.0f, static_cast<float>(12 + i), 4.0f);
    leg3 = new ModelRenderer(this, 0, 16);
    leg3->addBox(-2.0f, 0.0f, -2.0f, 4, 6, 4, f);
    leg3->setRotationPoint(-2.0f, static_cast<float>(12 + i), -4.0f);
    leg4 = new ModelRenderer(this, 0, 16);
    leg4->addBox(-2.0f, 0.0f, -2.0f, 4, 6, 4, f);
    leg4->setRotationPoint(2.0f, static_cast<float>(12 + i), -4.0f);
}

ModelCreeper::ModelCreeper() : ModelCreeper(0.0f)
{
}

void ModelCreeper::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)entity;
    setRotationAngles(f, f1, f2, f3, f4, f5);
    head->render(f5);
    body->render(f5);
    leg1->render(f5);
    leg2->render(f5);
    leg3->render(f5);
    leg4->render(f5);
}

void ModelCreeper::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f2;
    (void)f5;
    head->rotateAngleY = f3 / 57.29578f;
    head->rotateAngleX = f4 / 57.29578f;
    leg1->rotateAngleX = RevisionEngine::util::MathHelper::cos(f * 0.6662f) * 1.4f * f1;
    leg2->rotateAngleX = RevisionEngine::util::MathHelper::cos(f * 0.6662f + 3.141593f) * 1.4f * f1;
    leg3->rotateAngleX = RevisionEngine::util::MathHelper::cos(f * 0.6662f + 3.141593f) * 1.4f * f1;
    leg4->rotateAngleX = RevisionEngine::util::MathHelper::cos(f * 0.6662f) * 1.4f * f1;
}

} // namespace RevisionEngine

