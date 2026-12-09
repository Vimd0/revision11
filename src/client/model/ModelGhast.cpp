#include "client/model/ModelGhast.h"

#include "world/entity/Entity.h"
#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;
using RevisionEngine::util::Random;

ModelGhast::ModelGhast()
{
    const int byte0 = -16;
    body = new ModelRenderer(this, 0, 0);
    body->addBox(-8.0f, -8.0f, -8.0f, 16, 16, 16);
    body->rotationPointY += static_cast<float>(24 + byte0);
    Random random(1660LL);
    for (int i = 0; i < 9; i++)
    {
        tentacles[i] = new ModelRenderer(this, 0, 0);
        const float f = ((((static_cast<float>(i % 3) - static_cast<float>((i / 3) % 2) * 0.5f) + 0.25f) / 2.0f) * 2.0f - 1.0f) * 5.0f;
        const float f1 = ((static_cast<float>(i / 3) / 2.0f) * 2.0f - 1.0f) * 5.0f;
        const int j = random.nextInt(7) + 8;
        tentacles[i]->addBox(-1.0f, 0.0f, -1.0f, 2, j, 2);
        tentacles[i]->rotationPointX = f;
        tentacles[i]->rotationPointZ = f1;
        tentacles[i]->rotationPointY = static_cast<float>(31 + byte0);
    }
}

void ModelGhast::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f;
    (void)f1;
    (void)f3;
    (void)f4;
    (void)f5;
    for (int i = 0; i < 9; i++)
    {
        tentacles[i]->rotateAngleX = 0.2f * MathHelper::sin(f2 * 0.3f + static_cast<float>(i)) + 0.4f;
    }
}

void ModelGhast::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)entity;
    setRotationAngles(f, f1, f2, f3, f4, f5);
    body->render(f5);
    for (int i = 0; i < 9; i++)
    {
        tentacles[i]->render(f5);
    }
}

} // namespace RevisionEngine

