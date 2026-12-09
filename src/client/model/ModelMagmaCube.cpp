#include "client/model/ModelMagmaCube.h"

#include "world/entity/EntityLiving.h"
#include "world/entity/monster/EntityMagmaCube.h"
#include "world/entity/monster/EntitySlime.h"
#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

ModelMagmaCube::ModelMagmaCube()
{
    for (int i = 0; i < 8; i++)
    {
        int texU = 0;
        int texV = i;
        if (i == 2)
        {
            texU = 24;
            texV = 10;
        }
        else if (i == 3)
        {
            texU = 24;
            texV = 19;
        }
        field_40345_a[i] = new ModelRenderer(this, texU, texV);
        field_40345_a[i]->addBox(-4.0f, static_cast<float>(16 + i), -4.0f, 8, 1, 8, 0.0f);
    }
    field_40344_b = new ModelRenderer(this, 0, 16);
    field_40344_b->addBox(-2.0f, 18.0f, -2.0f, 4, 4, 4, 0.0f);
}

int ModelMagmaCube::func_40343_a()
{
    return 5;
}

void ModelMagmaCube::setLivingAnimations(EntityLiving* entityliving, float, float, float f2)
{
    EntityMagmaCube* entitymagmacube = dynamic_cast<EntityMagmaCube*>(entityliving);
    float f3 = entitymagmacube->prevSquishAmount + (entitymagmacube->squishAmount - entitymagmacube->prevSquishAmount) * f2;
    if (f3 < 0.0f)
    {
        f3 = 0.0f;
    }
    for (int i = 0; i < 8; i++)
    {
        field_40345_a[i]->rotationPointY = static_cast<float>(-(4 - i)) * f3 * 1.7f;
    }
}

void ModelMagmaCube::setRotationAngles(float, float, float, float, float, float)
{
}

void ModelMagmaCube::render(Entity*, float f, float f1, float f2, float f3, float f4, float f5)
{
    setRotationAngles(f, f1, f2, f3, f4, f5);
    field_40344_b->render(f5);
    for (int i = 0; i < 8; i++)
    {
        field_40345_a[i]->render(f5);
    }
}

} // namespace RevisionEngine

