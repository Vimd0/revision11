#include "client/model/ModelCow.h"

#include "platform/GL.h"
#include "client/model/ModelRenderer.h"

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

ModelCowBeta::ModelCowBeta(bool flipRumpRendering) : ModelQuadruped(12, 0.0f), udders(nullptr), horn1(nullptr), horn2(nullptr), flipRump(flipRumpRendering)
{
    head = new ModelRenderer(this, 0, 0);
    head->addBox(-4.0f, -4.0f, -6.0f, 8, 8, 6, 0.0f);
    head->setRotationPoint(0.0f, 4.0f, -8.0f);
    horn1 = new ModelRenderer(this, 22, 0);
    horn1->addBox(-4.0f, -5.0f, -4.0f, 1, 3, 1, 0.0f);
    horn1->setRotationPoint(0.0f, 3.0f, -7.0f);
    horn2 = new ModelRenderer(this, 22, 0);
    horn2->addBox(3.0f, -5.0f, -4.0f, 1, 3, 1, 0.0f);
    horn2->setRotationPoint(0.0f, 3.0f, -7.0f);
    udders = new ModelRenderer(this, 52, 0);
    udders->addBox(-2.0f, -3.0f, 0.0f, 4, 6, 2, 0.0f);
    udders->setRotationPoint(0.0f, 14.0f, 6.0f);
    udders->rotateAngleX = 1.570796f;
    body = new ModelRenderer(this, 18, 4);
    body->addBox(-6.0f, -10.0f, -7.0f, 12, 18, 10, 0.0f);
    body->setRotationPoint(0.0f, 5.0f, 2.0f);
    if (flipRump)
    {
        // The beta cow sheet draws the body's rear quad upside down.
        body->cubeList[0]->flipFaceVertically(3);
    }
    leg1->rotationPointX--;
    leg2->rotationPointX++;
    leg3->rotationPointX--;
    leg4->rotationPointX++;
    leg3->rotationPointZ--;
    leg4->rotationPointZ--;
}

void ModelCowBeta::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    ModelQuadruped::render(entity, f, f1, f2, f3, f4, f5);
    if (field_40301_k)
    {
        glPushMatrix();
        glTranslatef(0.0f, field_40331_g * f5, field_40332_n * f5);
        horn1->render(f5);
        horn2->render(f5);
        glPopMatrix();
        glPushMatrix();
        glScalef(0.5f, 0.5f, 0.5f);
        glTranslatef(0.0f, 24.0f * f5, 0.0f);
        udders->render(f5);
        glPopMatrix();
    }
    else
    {
        horn1->render(f5);
        horn2->render(f5);
        udders->render(f5);
    }
}

void ModelCowBeta::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    ModelQuadruped::setRotationAngles(f, f1, f2, f3, f4, f5);
    horn1->rotateAngleY = head->rotateAngleY;
    horn1->rotateAngleX = head->rotateAngleX;
    horn2->rotateAngleY = head->rotateAngleY;
    horn2->rotateAngleX = head->rotateAngleX;
}

} // namespace RevisionEngine

