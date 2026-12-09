#include "client/model/ModelDragon.h"

#include "platform/GL.h"
#include "world/entity/monster/EntityDragon.h"
#include "world/level/World.h"
#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"

#include <cmath>

namespace RevisionEngine
{

namespace
{

float updateRotations(double d)
{
    for (; d >= 180.0; d -= 360.0)
    {
    }
    for (; d < -180.0; d += 360.0)
    {
    }
    return static_cast<float>(d);
}

}  // namespace

ModelDragon::ModelDragon(float f)
{
    (void)f;
    textureWidth = 256;
    textureHeight = 256;
    setTextureOffset("body.body", 0, 0);
    setTextureOffset("wing.skin", -56, 88);
    setTextureOffset("wingtip.skin", -56, 144);
    setTextureOffset("rearleg.main", 0, 0);
    setTextureOffset("rearfoot.main", 112, 0);
    setTextureOffset("rearlegtip.main", 196, 0);
    setTextureOffset("head.upperhead", 112, 30);
    setTextureOffset("wing.bone", 112, 88);
    setTextureOffset("head.upperlip", 176, 44);
    setTextureOffset("jaw.jaw", 176, 65);
    setTextureOffset("frontleg.main", 112, 104);
    setTextureOffset("wingtip.bone", 112, 136);
    setTextureOffset("frontfoot.main", 144, 104);
    setTextureOffset("neck.box", 192, 104);
    setTextureOffset("frontlegtip.main", 226, 138);
    setTextureOffset("body.scale", 220, 53);
    setTextureOffset("head.scale", 0, 0);
    setTextureOffset("neck.scale", 48, 0);
    setTextureOffset("head.nostril", 112, 0);
    float f1 = -16.0f;
    head = new ModelRenderer(this, "head");
    head->addBox("upperlip", -6.0f, -1.0f, -8.0f + f1, 12, 5, 16);
    head->addBox("upperhead", -8.0f, -8.0f, 6.0f + f1, 16, 16, 16);
    head->mirror = true;
    head->addBox("scale", -5.0f, -12.0f, 12.0f + f1, 2, 4, 6);
    head->addBox("nostril", -5.0f, -3.0f, -6.0f + f1, 2, 2, 4);
    head->mirror = false;
    head->addBox("scale", 3.0f, -12.0f, 12.0f + f1, 2, 4, 6);
    head->addBox("nostril", 3.0f, -3.0f, -6.0f + f1, 2, 2, 4);
    jaw = new ModelRenderer(this, "jaw");
    jaw->setRotationPoint(0.0f, 4.0f, 8.0f + f1);
    jaw->addBox("jaw", -6.0f, 0.0f, -16.0f, 12, 4, 16);
    head->addChild(jaw);
    neck = new ModelRenderer(this, "neck");
    neck->addBox("box", -5.0f, -5.0f, -5.0f, 10, 10, 10);
    neck->addBox("scale", -1.0f, -9.0f, -3.0f, 2, 4, 6);
    body = new ModelRenderer(this, "body");
    body->setRotationPoint(0.0f, 4.0f, 8.0f);
    body->addBox("body", -12.0f, 0.0f, -16.0f, 24, 24, 64);
    body->addBox("scale", -1.0f, -6.0f, -10.0f, 2, 6, 12);
    body->addBox("scale", -1.0f, -6.0f, 10.0f, 2, 6, 12);
    body->addBox("scale", -1.0f, -6.0f, 30.0f, 2, 6, 12);
    wing = new ModelRenderer(this, "wing");
    wing->setRotationPoint(-12.0f, 5.0f, 2.0f);
    wing->addBox("bone", -56.0f, -4.0f, -4.0f, 56, 8, 8);
    wing->addBox("skin", -56.0f, 0.0f, 2.0f, 56, 0, 56);
    wingTip = new ModelRenderer(this, "wingtip");
    wingTip->setRotationPoint(-56.0f, 0.0f, 0.0f);
    wingTip->addBox("bone", -56.0f, -2.0f, -2.0f, 56, 4, 4);
    wingTip->addBox("skin", -56.0f, 0.0f, 2.0f, 56, 0, 56);
    wing->addChild(wingTip);
    frontLeg = new ModelRenderer(this, "frontleg");
    frontLeg->setRotationPoint(-12.0f, 20.0f, 2.0f);
    frontLeg->addBox("main", -4.0f, -4.0f, -4.0f, 8, 24, 8);
    frontLegTip = new ModelRenderer(this, "frontlegtip");
    frontLegTip->setRotationPoint(0.0f, 20.0f, -1.0f);
    frontLegTip->addBox("main", -3.0f, -1.0f, -3.0f, 6, 24, 6);
    frontLeg->addChild(frontLegTip);
    frontFoot = new ModelRenderer(this, "frontfoot");
    frontFoot->setRotationPoint(0.0f, 23.0f, 0.0f);
    frontFoot->addBox("main", -4.0f, 0.0f, -12.0f, 8, 4, 16);
    frontLegTip->addChild(frontFoot);
    rearLeg = new ModelRenderer(this, "rearleg");
    rearLeg->setRotationPoint(-16.0f, 16.0f, 42.0f);
    rearLeg->addBox("main", -8.0f, -4.0f, -8.0f, 16, 32, 16);
    rearLegTip = new ModelRenderer(this, "rearlegtip");
    rearLegTip->setRotationPoint(0.0f, 32.0f, -4.0f);
    rearLegTip->addBox("main", -6.0f, -2.0f, 0.0f, 12, 32, 12);
    rearLeg->addChild(rearLegTip);
    rearFoot = new ModelRenderer(this, "rearfoot");
    rearFoot->setRotationPoint(0.0f, 31.0f, 4.0f);
    rearFoot->addBox("main", -9.0f, 0.0f, -20.0f, 18, 6, 24);
    rearLegTip->addChild(rearFoot);
}

void ModelDragon::setLivingAnimations(EntityLiving* entityliving, float f, float f1, float f2)
{
    (void)entityliving;
    (void)f;
    (void)f1;
    field_40317_s = f2;
}

float ModelDragon::headPartYOffset(EntityDragon* dragon, int partIndex, double bodyY, double partY) const
{
    const int action = dragon->getAction();
    if (action == EntityDragon::LANDING || action == EntityDragon::TAKEOFF)
    {
        const int podiumY = dragon->worldObj->getTopSolidOrLiquidBlock(0, 0);
        const double dx = dragon->posX;
        const double dy = dragon->posY - static_cast<double>(podiumY);
        const double dz = dragon->posZ;
        float distance = static_cast<float>(std::sqrt(dx * dx + dy * dy + dz * dz) / 4.0);
        if (distance < 1.0f)
        {
            distance = 1.0f;
        }
        return static_cast<float>(partIndex) / distance;
    }
    if (action == EntityDragon::SITTING_FLAMING || action == EntityDragon::SITTING_SCANNING || action == EntityDragon::SITTING_ATTACKING)
    {
        return static_cast<float>(partIndex);
    }
    if (partIndex == 6)
    {
        return 0.0f;
    }
    return static_cast<float>(partY - bodyY);
}

void ModelDragon::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f;
    (void)f1;
    (void)f2;
    (void)f3;
    (void)f4;
    glPushMatrix();
    EntityDragon* entitydragon = static_cast<EntityDragon*>(entity);
    float f6 = entitydragon->field_40173_aw + (entitydragon->field_40172_ax - entitydragon->field_40173_aw) * field_40317_s;
    jaw->rotateAngleX = (RevisionEngine::util::MathHelper::sin(f6 * 3.141593f * 2.0f) + 1.0f) * 0.2f;
    float f7 = RevisionEngine::util::MathHelper::sin(f6 * 3.141593f * 2.0f - 1.0f) + 1.0f;
    f7 = (f7 * f7 * 1.0f + f7 * 2.0f) * 0.05f;
    glTranslatef(0.0f, f7 - 2.0f, -3.0f);
    glRotatef(f7 * 2.0f, 1.0f, 0.0f, 0.0f);
    float f8 = -30.0f;
    float f9 = 22.0f;
    float f10 = 0.0f;
    float f11 = 1.5f;
    double ad[3];
    entitydragon->func_40160_a(6, field_40317_s, ad);
    double s5[3];
    double s10[3];
    entitydragon->func_40160_a(5, field_40317_s, s5);
    entitydragon->func_40160_a(10, field_40317_s, s10);
    float f12 = updateRotations(s5[0] - s10[0]);
    float f13 = updateRotations(s5[0] + (double)(f12 / 2.0f));
    f8 += 2.0f;
    float f14 = 0.0f;
    float f15 = f6 * 3.141593f * 2.0f;
    f8 = 20.0f;
    f9 = -12.0f;
    for (int i = 0; i < 5; i++)
    {
        double ad3[3];
        entitydragon->func_40160_a(5 - i, field_40317_s, ad3);
        f14 = (float)RevisionEngine::util::MathHelper::cos((float)i * 0.45f + f15) * 0.15f;
        neck->rotateAngleY = ((updateRotations(ad3[0] - ad[0]) * 3.141593f) / 180.0f) * f11;
        neck->rotateAngleX = f14 + (headPartYOffset(entitydragon, i, ad[1], ad3[1]) * 3.141593f) / 180.0f * f11 * 5.0f;
        neck->rotateAngleZ = ((-updateRotations(ad3[0] - (double)f13) * 3.141593f) / 180.0f) * f11;
        neck->rotationPointY = f8;
        neck->rotationPointZ = f9;
        neck->rotationPointX = f10;
        f8 = (float)((double)f8 + RevisionEngine::util::MathHelper::sin(neck->rotateAngleX) * 10.0);
        f9 = (float)((double)f9 - RevisionEngine::util::MathHelper::cos(neck->rotateAngleY) * RevisionEngine::util::MathHelper::cos(neck->rotateAngleX) * 10.0);
        f10 = (float)((double)f10 - RevisionEngine::util::MathHelper::sin(neck->rotateAngleY) * RevisionEngine::util::MathHelper::cos(neck->rotateAngleX) * 10.0);
        neck->render(f5);
    }

    head->rotationPointY = f8;
    head->rotationPointZ = f9;
    head->rotationPointX = f10;
    double ad1[3];
    entitydragon->func_40160_a(0, field_40317_s, ad1);
    head->rotateAngleY = ((updateRotations(ad1[0] - ad[0]) * 3.141593f) / 180.0f) * 1.0f;
    head->rotateAngleX = (headPartYOffset(entitydragon, 6, ad[1], ad1[1]) * 3.141593f) / 180.0f * f11 * 5.0f;
    head->rotateAngleZ = ((-updateRotations(ad1[0] - (double)f13) * 3.141593f) / 180.0f) * 1.0f;
    head->render(f5);
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.0f);
    glRotatef(-f12 * f11 * 1.0f, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -1.0f, 0.0f);
    body->rotateAngleZ = 0.0f;
    body->render(f5);
    for (int j = 0; j < 2; j++)
    {
        glEnable(2884);
        float f16 = f6 * 3.141593f * 2.0f;
        wing->rotateAngleX = 0.125f - (float)RevisionEngine::util::MathHelper::cos(f16) * 0.2f;
        wing->rotateAngleY = 0.25f;
        wing->rotateAngleZ = (float)(RevisionEngine::util::MathHelper::sin(f16) + 0.125) * 0.8f;
        wingTip->rotateAngleZ = -(float)(RevisionEngine::util::MathHelper::sin(f16 + 2.0f) + 0.5) * 0.75f;
        rearLeg->rotateAngleX = 1.0f + f7 * 0.1f;
        rearLegTip->rotateAngleX = 0.5f + f7 * 0.1f;
        rearFoot->rotateAngleX = 0.75f + f7 * 0.1f;
        frontLeg->rotateAngleX = 1.3f + f7 * 0.1f;
        frontLegTip->rotateAngleX = -0.5f - f7 * 0.1f;
        frontFoot->rotateAngleX = 0.75f + f7 * 0.1f;
        wing->render(f5);
        frontLeg->render(f5);
        rearLeg->render(f5);
        glScalef(-1.0f, 1.0f, 1.0f);
        if (j == 0)
        {
            glCullFace(1028);
        }
    }

    glPopMatrix();
    glCullFace(1029);
    glDisable(2884);
    f14 = -(float)RevisionEngine::util::MathHelper::sin(f6 * 3.141593f * 2.0f) * 0.0f;
    f15 = f6 * 3.141593f * 2.0f;
    f8 = 10.0f;
    f9 = 60.0f;
    f10 = 0.0f;
    entitydragon->func_40160_a(11, field_40317_s, ad);
    for (int k = 0; k < 12; k++)
    {
        double ad2[3];
        entitydragon->func_40160_a(12 + k, field_40317_s, ad2);
        f14 = (float)((double)f14 + RevisionEngine::util::MathHelper::sin((float)k * 0.45f + f15) * 0.05000000074505806);
        neck->rotateAngleY = ((updateRotations(ad2[0] - ad[0]) * f11 + 180.0f) * 3.141593f) / 180.0f;
        neck->rotateAngleX = f14 + (((float)(ad2[1] - ad[1]) * 3.141593f) / 180.0f) * f11 * 5.0f;
        neck->rotateAngleZ = ((updateRotations(ad2[0] - (double)f13) * 3.141593f) / 180.0f) * f11;
        neck->rotationPointY = f8;
        neck->rotationPointZ = f9;
        neck->rotationPointX = f10;
        f8 = (float)((double)f8 + RevisionEngine::util::MathHelper::sin(neck->rotateAngleX) * 10.0);
        f9 = (float)((double)f9 - RevisionEngine::util::MathHelper::cos(neck->rotateAngleY) * RevisionEngine::util::MathHelper::cos(neck->rotateAngleX) * 10.0);
        f10 = (float)((double)f10 - RevisionEngine::util::MathHelper::sin(neck->rotateAngleY) * RevisionEngine::util::MathHelper::cos(neck->rotateAngleX) * 10.0);
        neck->render(f5);
    }

    glPopMatrix();
}

void ModelDragon::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    ModelBase::setRotationAngles(f, f1, f2, f3, f4, f5);
}

}  // namespace RevisionEngine

