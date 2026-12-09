#include "client/model/ModelBlaze.h"

#include "world/entity/Entity.h"
#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

ModelBlaze::ModelBlaze()
{
    for (int i = 0; i < 12; i++)
    {
        field_40323_a[i] = new ModelRenderer(this, 0, 16);
        field_40323_a[i]->addBox(0.0f, 0.0f, 0.0f, 2, 8, 2);
    }

    field_40322_b = new ModelRenderer(this, 0, 0);
    field_40322_b->addBox(-4.0f, -4.0f, -4.0f, 8, 8, 8);
}

int ModelBlaze::func_40321_a()
{
    return 8;
}

void ModelBlaze::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)entity;
    setRotationAngles(f, f1, f2, f3, f4, f5);
    field_40322_b->render(f5);
    for (int i = 0; i < 12; i++)
    {
        field_40323_a[i]->render(f5);
    }
}

void ModelBlaze::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f;
    (void)f1;
    (void)f5;
    float f6 = f2 * 3.141593f * -0.1f;
    for (int i = 0; i < 4; i++)
    {
        field_40323_a[i]->rotationPointY = -2.0f + MathHelper::cos((static_cast<float>(i * 2) + f2) * 0.25f);
        field_40323_a[i]->rotationPointX = MathHelper::cos(f6) * 9.0f;
        field_40323_a[i]->rotationPointZ = MathHelper::sin(f6) * 9.0f;
        f6 += 1.570796f;
    }

    f6 = 0.7853982f + f2 * 3.141593f * 0.03f;
    for (int j = 4; j < 8; j++)
    {
        field_40323_a[j]->rotationPointY = 2.0f + MathHelper::cos((static_cast<float>(j * 2) + f2) * 0.25f);
        field_40323_a[j]->rotationPointX = MathHelper::cos(f6) * 7.0f;
        field_40323_a[j]->rotationPointZ = MathHelper::sin(f6) * 7.0f;
        f6 += 1.570796f;
    }

    f6 = 0.4712389f + f2 * 3.141593f * -0.05f;
    for (int k = 8; k < 12; k++)
    {
        field_40323_a[k]->rotationPointY = 11.0f + MathHelper::cos((static_cast<float>(k) * 1.5f + f2) * 0.5f);
        field_40323_a[k]->rotationPointX = MathHelper::cos(f6) * 5.0f;
        field_40323_a[k]->rotationPointZ = MathHelper::sin(f6) * 5.0f;
        f6 += 1.570796f;
    }

    field_40322_b->rotateAngleY = f3 / 57.29578f;
    field_40322_b->rotateAngleX = f4 / 57.29578f;
}

} // namespace RevisionEngine

