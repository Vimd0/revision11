#include "client/model/ModelChicken.h"

#include "platform/GL.h"
#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

ModelChicken::ModelChicken()
{
    int byte0 = 16;
    head = new ModelRenderer(this, 0, 0);
    head->addBox(-2.0f, -6.0f, -2.0f, 4, 6, 3, 0.0f);
    head->setRotationPoint(0.0f, static_cast<float>(-1 + byte0), -4.0f);
    bill = new ModelRenderer(this, 14, 0);
    bill->addBox(-2.0f, -4.0f, -4.0f, 4, 2, 2, 0.0f);
    bill->setRotationPoint(0.0f, static_cast<float>(-1 + byte0), -4.0f);
    chin = new ModelRenderer(this, 14, 4);
    chin->addBox(-1.0f, -2.0f, -3.0f, 2, 2, 2, 0.0f);
    chin->setRotationPoint(0.0f, static_cast<float>(-1 + byte0), -4.0f);
    body = new ModelRenderer(this, 0, 9);
    body->addBox(-3.0f, -4.0f, -3.0f, 6, 8, 6, 0.0f);
    body->setRotationPoint(0.0f, static_cast<float>(0 + byte0), 0.0f);
    rightLeg = new ModelRenderer(this, 26, 0);
    rightLeg->addBox(-1.0f, 0.0f, -3.0f, 3, 5, 3);
    rightLeg->setRotationPoint(-2.0f, static_cast<float>(3 + byte0), 1.0f);
    leftLeg = new ModelRenderer(this, 26, 0);
    leftLeg->addBox(-1.0f, 0.0f, -3.0f, 3, 5, 3);
    leftLeg->setRotationPoint(1.0f, static_cast<float>(3 + byte0), 1.0f);
    rightWing = new ModelRenderer(this, 24, 13);
    rightWing->addBox(0.0f, 0.0f, -3.0f, 1, 4, 6);
    rightWing->setRotationPoint(-4.0f, static_cast<float>(-3 + byte0), 0.0f);
    leftWing = new ModelRenderer(this, 24, 13);
    leftWing->addBox(-1.0f, 0.0f, -3.0f, 1, 4, 6);
    leftWing->setRotationPoint(4.0f, static_cast<float>(-3 + byte0), 0.0f);
}

void ModelChicken::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)entity;
    setRotationAngles(f, f1, f2, f3, f4, f5);
    if (field_40301_k)
    {
        float f6 = 2.0f;
        glPushMatrix();
        glTranslatef(0.0f, 5.0f * f5, 2.0f * f5);
        head->render(f5);
        bill->render(f5);
        chin->render(f5);
        glPopMatrix();
        glPushMatrix();
        glScalef(1.0f / f6, 1.0f / f6, 1.0f / f6);
        glTranslatef(0.0f, 24.0f * f5, 0.0f);
        body->render(f5);
        rightLeg->render(f5);
        leftLeg->render(f5);
        rightWing->render(f5);
        leftWing->render(f5);
        glPopMatrix();
    }
    else
    {
        head->render(f5);
        bill->render(f5);
        chin->render(f5);
        body->render(f5);
        rightLeg->render(f5);
        leftLeg->render(f5);
        rightWing->render(f5);
        leftWing->render(f5);
    }
}

void ModelChicken::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f5;
    head->rotateAngleX = -(f4 / 57.29578f);
    head->rotateAngleY = f3 / 57.29578f;
    bill->rotateAngleX = head->rotateAngleX;
    bill->rotateAngleY = head->rotateAngleY;
    chin->rotateAngleX = head->rotateAngleX;
    chin->rotateAngleY = head->rotateAngleY;
    body->rotateAngleX = 1.570796f;
    rightLeg->rotateAngleX = RevisionEngine::util::MathHelper::cos(f * 0.6662f) * 1.4f * f1;
    leftLeg->rotateAngleX = RevisionEngine::util::MathHelper::cos(f * 0.6662f + 3.141593f) * 1.4f * f1;
    rightWing->rotateAngleZ = f2;
    leftWing->rotateAngleZ = -f2;
}

} // namespace RevisionEngine

