#include "client/model/ModelSnowMan.h"

#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

ModelSnowMan::ModelSnowMan()
{
    float f = 4.0f;
    float f1 = 0.0f;

    field_40305_c = (new ModelRenderer(this, 0, 0))->setTextureSize(64, 64);
    field_40305_c->addBox(-4.0f, -8.0f, -4.0f, 8, 8, 8, f1 - 0.5f);
    field_40305_c->setRotationPoint(0.0f, 0.0f + f, 0.0f);

    field_40302_d = (new ModelRenderer(this, 32, 0))->setTextureSize(64, 64);
    field_40302_d->addBox(-1.0f, 0.0f, -1.0f, 12, 2, 2, f1 - 0.5f);
    field_40302_d->setRotationPoint(0.0f, (0.0f + f + 9.0f) - 7.0f, 0.0f);

    field_40303_e = (new ModelRenderer(this, 32, 0))->setTextureSize(64, 64);
    field_40303_e->addBox(-1.0f, 0.0f, -1.0f, 12, 2, 2, f1 - 0.5f);
    field_40303_e->setRotationPoint(0.0f, (0.0f + f + 9.0f) - 7.0f, 0.0f);

    field_40306_a = (new ModelRenderer(this, 0, 16))->setTextureSize(64, 64);
    field_40306_a->addBox(-5.0f, -10.0f, -5.0f, 10, 10, 10, f1 - 0.5f);
    field_40306_a->setRotationPoint(0.0f, 0.0f + f + 9.0f, 0.0f);

    field_40304_b = (new ModelRenderer(this, 0, 36))->setTextureSize(64, 64);
    field_40304_b->addBox(-6.0f, -12.0f, -6.0f, 12, 12, 12, f1 - 0.5f);
    field_40304_b->setRotationPoint(0.0f, 0.0f + f + 20.0f, 0.0f);
}

void ModelSnowMan::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    ModelBase::setRotationAngles(f, f1, f2, f3, f4, f5);
    field_40305_c->rotateAngleY = f3 / 57.29578f;
    field_40305_c->rotateAngleX = f4 / 57.29578f;
    field_40306_a->rotateAngleY = (f3 / 57.29578f) * 0.25f;
    float f6 = RevisionEngine::util::MathHelper::sin(field_40306_a->rotateAngleY);
    float f7 = RevisionEngine::util::MathHelper::cos(field_40306_a->rotateAngleY);
    field_40302_d->rotateAngleZ = 1.0f;
    field_40303_e->rotateAngleZ = -1.0f;
    field_40302_d->rotateAngleY = 0.0f + field_40306_a->rotateAngleY;
    field_40303_e->rotateAngleY = 3.141593f + field_40306_a->rotateAngleY;
    field_40302_d->rotationPointX = f7 * 5.0f;
    field_40302_d->rotationPointZ = -f6 * 5.0f;
    field_40303_e->rotationPointX = -f7 * 5.0f;
    field_40303_e->rotationPointZ = f6 * 5.0f;
}

void ModelSnowMan::render(Entity*, float f, float f1, float f2, float f3, float f4, float f5)
{
    setRotationAngles(f, f1, f2, f3, f4, f5);
    field_40306_a->render(f5);
    field_40304_b->render(f5);
    field_40305_c->render(f5);
    field_40302_d->render(f5);
    field_40303_e->render(f5);
}

} // namespace RevisionEngine
