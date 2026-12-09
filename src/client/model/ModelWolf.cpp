#include "client/model/ModelWolf.h"

#include "platform/GL.h"
#include "world/entity/animal/EntityWolf.h"
#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

ModelWolf::ModelWolf()
{
    float f = 0.0f;
    float f1 = 13.5f;
    wolfHeadMain = new ModelRenderer(this, 0, 0);
    wolfHeadMain->addBox(-3.0f, -3.0f, -2.0f, 6, 6, 4, f);
    wolfHeadMain->setRotationPoint(-1.0f, f1, -7.0f);
    wolfBody = new ModelRenderer(this, 18, 14);
    wolfBody->addBox(-4.0f, -2.0f, -3.0f, 6, 9, 6, f);
    wolfBody->setRotationPoint(0.0f, 14.0f, 2.0f);
    wolfMane = new ModelRenderer(this, 21, 0);
    wolfMane->addBox(-4.0f, -3.0f, -3.0f, 8, 6, 7, f);
    wolfMane->setRotationPoint(-1.0f, 14.0f, 2.0f);
    wolfLeg1 = new ModelRenderer(this, 0, 18);
    wolfLeg1->addBox(-1.0f, 0.0f, -1.0f, 2, 8, 2, f);
    wolfLeg1->setRotationPoint(-2.5f, 16.0f, 7.0f);
    wolfLeg2 = new ModelRenderer(this, 0, 18);
    wolfLeg2->addBox(-1.0f, 0.0f, -1.0f, 2, 8, 2, f);
    wolfLeg2->setRotationPoint(0.5f, 16.0f, 7.0f);
    wolfLeg3 = new ModelRenderer(this, 0, 18);
    wolfLeg3->addBox(-1.0f, 0.0f, -1.0f, 2, 8, 2, f);
    wolfLeg3->setRotationPoint(-2.5f, 16.0f, -4.0f);
    wolfLeg4 = new ModelRenderer(this, 0, 18);
    wolfLeg4->addBox(-1.0f, 0.0f, -1.0f, 2, 8, 2, f);
    wolfLeg4->setRotationPoint(0.5f, 16.0f, -4.0f);
    wolfTail = new ModelRenderer(this, 9, 18);
    wolfTail->addBox(-1.0f, 0.0f, -1.0f, 2, 8, 2, f);
    wolfTail->setRotationPoint(-1.0f, 12.0f, 8.0f);
    wolfHeadMain->setTextureOffset(16, 14)->addBox(-3.0f, -5.0f, 0.0f, 2, 2, 1, f);
    wolfHeadMain->setTextureOffset(16, 14)->addBox(1.0f, -5.0f, 0.0f, 2, 2, 1, f);
    wolfHeadMain->setTextureOffset(0, 10)->addBox(-1.5f, 0.0f, -5.0f, 3, 3, 4, f);
}

void ModelWolf::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    ModelBase::render(entity, f, f1, f2, f3, f4, f5);
    setRotationAngles(f, f1, f2, f3, f4, f5);
    if (field_40301_k)
    {
        float f6 = 2.0f;
        glPushMatrix();
        glTranslatef(0.0f, 5.0f * f5, 2.0f * f5);
        wolfHeadMain->renderWithRotation(f5);
        glPopMatrix();
        glPushMatrix();
        glScalef(1.0f / f6, 1.0f / f6, 1.0f / f6);
        glTranslatef(0.0f, 24.0f * f5, 0.0f);
        wolfBody->render(f5);
        wolfLeg1->render(f5);
        wolfLeg2->render(f5);
        wolfLeg3->render(f5);
        wolfLeg4->render(f5);
        wolfTail->renderWithRotation(f5);
        wolfMane->render(f5);
        glPopMatrix();
    }
    else
    {
        wolfHeadMain->renderWithRotation(f5);
        wolfBody->render(f5);
        wolfLeg1->render(f5);
        wolfLeg2->render(f5);
        wolfLeg3->render(f5);
        wolfLeg4->render(f5);
        wolfTail->renderWithRotation(f5);
        wolfMane->render(f5);
    }
}

void ModelWolf::setLivingAnimations(EntityLiving* entityliving, float f, float f1, float f2)
{
    EntityWolf* entitywolf = static_cast<EntityWolf*>(entityliving);
    if (entitywolf->isAngry())
    {
        wolfTail->rotateAngleY = 0.0f;
    }
    else
    {
        wolfTail->rotateAngleY = RevisionEngine::util::MathHelper::cos(f * 0.6662f) * 1.4f * f1;
    }
    if (entitywolf->isSitting())
    {
        wolfMane->setRotationPoint(-1.0f, 16.0f, -3.0f);
        wolfMane->rotateAngleX = 1.256637f;
        wolfMane->rotateAngleY = 0.0f;
        wolfBody->setRotationPoint(0.0f, 18.0f, 0.0f);
        wolfBody->rotateAngleX = 0.7853982f;
        wolfTail->setRotationPoint(-1.0f, 21.0f, 6.0f);
        wolfLeg1->setRotationPoint(-2.5f, 22.0f, 2.0f);
        wolfLeg1->rotateAngleX = 4.712389f;
        wolfLeg2->setRotationPoint(0.5f, 22.0f, 2.0f);
        wolfLeg2->rotateAngleX = 4.712389f;
        wolfLeg3->rotateAngleX = 5.811947f;
        wolfLeg3->setRotationPoint(-2.49f, 17.0f, -4.0f);
        wolfLeg4->rotateAngleX = 5.811947f;
        wolfLeg4->setRotationPoint(0.51f, 17.0f, -4.0f);
    }
    else
    {
        wolfBody->setRotationPoint(0.0f, 14.0f, 2.0f);
        wolfBody->rotateAngleX = 1.570796f;
        wolfMane->setRotationPoint(-1.0f, 14.0f, -3.0f);
        wolfMane->rotateAngleX = wolfBody->rotateAngleX;
        wolfTail->setRotationPoint(-1.0f, 12.0f, 8.0f);
        wolfLeg1->setRotationPoint(-2.5f, 16.0f, 7.0f);
        wolfLeg2->setRotationPoint(0.5f, 16.0f, 7.0f);
        wolfLeg3->setRotationPoint(-2.5f, 16.0f, -4.0f);
        wolfLeg4->setRotationPoint(0.5f, 16.0f, -4.0f);
        wolfLeg1->rotateAngleX = RevisionEngine::util::MathHelper::cos(f * 0.6662f) * 1.4f * f1;
        wolfLeg2->rotateAngleX = RevisionEngine::util::MathHelper::cos(f * 0.6662f + 3.141593f) * 1.4f * f1;
        wolfLeg3->rotateAngleX = RevisionEngine::util::MathHelper::cos(f * 0.6662f + 3.141593f) * 1.4f * f1;
        wolfLeg4->rotateAngleX = RevisionEngine::util::MathHelper::cos(f * 0.6662f) * 1.4f * f1;
    }
    float f3 = entitywolf->getInterestedAngle(f2) + entitywolf->getShakeAngle(f2, 0.0f);
    wolfHeadMain->rotateAngleZ = f3;
    wolfMane->rotateAngleZ = entitywolf->getShakeAngle(f2, -0.08f);
    wolfBody->rotateAngleZ = entitywolf->getShakeAngle(f2, -0.16f);
    wolfTail->rotateAngleZ = entitywolf->getShakeAngle(f2, -0.2f);
    if (entitywolf->getWolfShaking())
    {
        float f4 = entitywolf->getEntityBrightness(f2) * entitywolf->getShadingWhileShaking(f2);
        glColor3f(f4, f4, f4);
    }
}

void ModelWolf::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f;
    (void)f1;
    (void)f3;
    (void)f5;
    ModelBase::setRotationAngles(f, f1, f2, f3, f4, f5);
    wolfHeadMain->rotateAngleX = f4 / 57.29578f;
    wolfHeadMain->rotateAngleY = f3 / 57.29578f;
    wolfTail->rotateAngleX = f2;
}

} // namespace RevisionEngine

