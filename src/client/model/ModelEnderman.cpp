#include "client/model/ModelEnderman.h"

#include "client/model/ModelRenderer.h"

namespace RevisionEngine
{

ModelEnderman::ModelEnderman() : ModelBiped(0.0f, -14.0f)
{
    isCarrying = false;
    isAttacking = false;
    const float f = -14.0f;
    const float f1 = 0.0f;
    bipedHeadwear = new ModelRenderer(this, 0, 16);
    bipedHeadwear->addBox(-4.0f, -8.0f, -4.0f, 8, 8, 8, f1 - 0.5f);
    bipedHeadwear->setRotationPoint(0.0f, 0.0f + f, 0.0f);
    bipedBody = new ModelRenderer(this, 32, 16);
    bipedBody->addBox(-4.0f, 0.0f, -2.0f, 8, 12, 4, f1);
    bipedBody->setRotationPoint(0.0f, 0.0f + f, 0.0f);
    bipedRightArm = new ModelRenderer(this, 56, 0);
    bipedRightArm->addBox(-1.0f, -2.0f, -1.0f, 2, 30, 2, f1);
    bipedRightArm->setRotationPoint(-3.0f, 2.0f + f, 0.0f);
    bipedLeftArm = new ModelRenderer(this, 56, 0);
    bipedLeftArm->mirror = true;
    bipedLeftArm->addBox(-1.0f, -2.0f, -1.0f, 2, 30, 2, f1);
    bipedLeftArm->setRotationPoint(5.0f, 2.0f + f, 0.0f);
    bipedRightLeg = new ModelRenderer(this, 56, 0);
    bipedRightLeg->addBox(-1.0f, 0.0f, -1.0f, 2, 30, 2, f1);
    bipedRightLeg->setRotationPoint(-2.0f, 12.0f + f, 0.0f);
    bipedLeftLeg = new ModelRenderer(this, 56, 0);
    bipedLeftLeg->mirror = true;
    bipedLeftLeg->addBox(-1.0f, 0.0f, -1.0f, 2, 30, 2, f1);
    bipedLeftLeg->setRotationPoint(2.0f, 12.0f + f, 0.0f);
}

void ModelEnderman::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    ModelBiped::setRotationAngles(f, f1, f2, f3, f4, f5);
    bipedHead->showModel = true;
    const float f6 = -14.0f;
    bipedBody->rotateAngleX = 0.0f;
    bipedBody->rotationPointY = f6;
    bipedBody->rotationPointZ = -0.0f;
    bipedRightLeg->rotateAngleX -= 0.0f;
    bipedLeftLeg->rotateAngleX -= 0.0f;
    bipedRightArm->rotateAngleX *= 0.5f;
    bipedLeftArm->rotateAngleX *= 0.5f;
    bipedRightLeg->rotateAngleX *= 0.5f;
    bipedLeftLeg->rotateAngleX *= 0.5f;
    const float f7 = 0.4f;
    if (bipedRightArm->rotateAngleX > f7)
    {
        bipedRightArm->rotateAngleX = f7;
    }
    if (bipedLeftArm->rotateAngleX > f7)
    {
        bipedLeftArm->rotateAngleX = f7;
    }
    if (bipedRightArm->rotateAngleX < -f7)
    {
        bipedRightArm->rotateAngleX = -f7;
    }
    if (bipedLeftArm->rotateAngleX < -f7)
    {
        bipedLeftArm->rotateAngleX = -f7;
    }
    if (bipedRightLeg->rotateAngleX > f7)
    {
        bipedRightLeg->rotateAngleX = f7;
    }
    if (bipedLeftLeg->rotateAngleX > f7)
    {
        bipedLeftLeg->rotateAngleX = f7;
    }
    if (bipedRightLeg->rotateAngleX < -f7)
    {
        bipedRightLeg->rotateAngleX = -f7;
    }
    if (bipedLeftLeg->rotateAngleX < -f7)
    {
        bipedLeftLeg->rotateAngleX = -f7;
    }
    if (isCarrying)
    {
        bipedRightArm->rotateAngleX = -0.5f;
        bipedLeftArm->rotateAngleX = -0.5f;
        bipedRightArm->rotateAngleZ = 0.05f;
        bipedLeftArm->rotateAngleZ = -0.05f;
    }
    bipedRightArm->rotationPointZ = 0.0f;
    bipedLeftArm->rotationPointZ = 0.0f;
    bipedRightLeg->rotationPointZ = 0.0f;
    bipedLeftLeg->rotationPointZ = 0.0f;
    bipedRightLeg->rotationPointY = 9.0f + f6;
    bipedLeftLeg->rotationPointY = 9.0f + f6;
    bipedHead->rotationPointZ = -0.0f;
    bipedHead->rotationPointY = f6 + 1.0f;
    bipedHeadwear->rotationPointX = bipedHead->rotationPointX;
    bipedHeadwear->rotationPointY = bipedHead->rotationPointY;
    bipedHeadwear->rotationPointZ = bipedHead->rotationPointZ;
    bipedHeadwear->rotateAngleX = bipedHead->rotateAngleX;
    bipedHeadwear->rotateAngleY = bipedHead->rotateAngleY;
    bipedHeadwear->rotateAngleZ = bipedHead->rotateAngleZ;
    if (isAttacking)
    {
        const float f8 = 1.0f;
        bipedHead->rotationPointY -= f8 * 5.0f;
    }
}

} // namespace RevisionEngine

