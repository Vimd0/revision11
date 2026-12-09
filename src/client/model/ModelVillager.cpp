#include "client/model/ModelVillager.h"

#include "world/entity/Entity.h"
#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

ModelVillager::ModelVillager() : ModelVillager(0.0f)
{
}

ModelVillager::ModelVillager(float f) : ModelVillager(f, 0.0f)
{
}

ModelVillager::ModelVillager(float f, float f1)
{
    field_40334_f = 0;
    field_40335_g = 0;
    field_40341_n = false;
    field_40342_o = false;
    renderHood = false;
    const int byte0 = 64;
    const int byte1 = 64;
    field_40340_a = (new ModelRenderer(this))->setTextureSize(byte0, byte1);
    field_40340_a->setRotationPoint(0.0f, 0.0f + f1, 0.0f);
    field_40340_a->setTextureOffset(0, 0)->addBox(-4.0f, -10.0f, -4.0f, 8, 10, 8, f);
    field_40340_a->setTextureOffset(24, 0)->addBox(-1.0f, -3.0f, -6.0f, 2, 4, 2, f);
    // texOffs 32,0, the unused layer beside the head UV.
    villagerHood = (new ModelRenderer(this))->setTextureSize(byte0, byte1);
    villagerHood->setRotationPoint(0.0f, 0.0f + f1, 0.0f);
    villagerHood->setTextureOffset(32, 0)->addBox(-4.0f, -10.0f, -4.0f, 8, 12, 8, f + 0.5f);
    field_40338_b = (new ModelRenderer(this))->setTextureSize(byte0, byte1);
    field_40338_b->setRotationPoint(0.0f, 0.0f + f1, 0.0f);
    field_40338_b->setTextureOffset(16, 20)->addBox(-4.0f, 0.0f, -3.0f, 8, 12, 6, f);
    field_40338_b->setTextureOffset(0, 38)->addBox(-4.0f, 0.0f, -3.0f, 8, 18, 6, f + 0.5f);
    field_40339_c = (new ModelRenderer(this))->setTextureSize(byte0, byte1);
    field_40339_c->setRotationPoint(0.0f, 0.0f + f1 + 2.0f, 0.0f);
    field_40339_c->setTextureOffset(44, 22)->addBox(-8.0f, -2.0f, -2.0f, 4, 8, 4, f);
    field_40339_c->setTextureOffset(44, 22)->addBox(4.0f, -2.0f, -2.0f, 4, 8, 4, f);
    field_40339_c->setTextureOffset(40, 38)->addBox(-4.0f, 2.0f, -2.0f, 8, 4, 4, f);
    field_40336_d = (new ModelRenderer(this, 0, 22))->setTextureSize(byte0, byte1);
    field_40336_d->setRotationPoint(-2.0f, 12.0f + f1, 0.0f);
    field_40336_d->addBox(-2.0f, 0.0f, -2.0f, 4, 12, 4, f);
    field_40337_e = (new ModelRenderer(this, 0, 22))->setTextureSize(byte0, byte1);
    field_40337_e->mirror = true;
    field_40337_e->setRotationPoint(2.0f, 12.0f + f1, 0.0f);
    field_40337_e->addBox(-2.0f, 0.0f, -2.0f, 4, 12, 4, f);
}

void ModelVillager::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)entity;
    setRotationAngles(f, f1, f2, f3, f4, f5);
    field_40340_a->render(f5);
    if (renderHood)
    {
        villagerHood->render(f5);
    }
    field_40338_b->render(f5);
    field_40336_d->render(f5);
    field_40337_e->render(f5);
    field_40339_c->render(f5);
}

void ModelVillager::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f2;
    (void)f5;
    field_40340_a->rotateAngleY = f3 / 57.29578f;
    field_40340_a->rotateAngleX = f4 / 57.29578f;
    villagerHood->rotateAngleY = field_40340_a->rotateAngleY;
    villagerHood->rotateAngleX = field_40340_a->rotateAngleX;
    field_40339_c->rotationPointY = 3.0f;
    field_40339_c->rotationPointZ = -1.0f;
    field_40339_c->rotateAngleX = -0.75f;
    field_40336_d->rotateAngleX = MathHelper::cos(f * 0.6662f) * 1.4f * f1 * 0.5f;
    field_40337_e->rotateAngleX = MathHelper::cos(f * 0.6662f + 3.141593f) * 1.4f * f1 * 0.5f;
    field_40336_d->rotateAngleY = 0.0f;
    field_40337_e->rotateAngleY = 0.0f;
}

} // namespace RevisionEngine

