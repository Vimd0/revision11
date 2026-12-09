#include "client/model/ModelSquid.h"

#include <cmath>

#include "world/entity/Entity.h"
#include "client/model/ModelRenderer.h"

namespace RevisionEngine
{

ModelSquid::ModelSquid()
{
    const int byte0 = -16;
    squidBody = new ModelRenderer(this, 0, 0);
    squidBody->addBox(-6.0f, -8.0f, -6.0f, 12, 16, 12);
    squidBody->rotationPointY += static_cast<float>(24 + byte0);
    for (int i = 0; i < 8; i++)
    {
        squidTentacles[i] = new ModelRenderer(this, 48, 0);
        double d = static_cast<double>(i) * 3.1415926535897931 * 2.0 / 8.0;
        float f = static_cast<float>(std::cos(d)) * 5.0f;
        float f1 = static_cast<float>(std::sin(d)) * 5.0f;
        squidTentacles[i]->addBox(-1.0f, 0.0f, -1.0f, 2, 18, 2);
        squidTentacles[i]->rotationPointX = f;
        squidTentacles[i]->rotationPointZ = f1;
        squidTentacles[i]->rotationPointY = static_cast<float>(31 + byte0);
        d = static_cast<double>(i) * 3.1415926535897931 * -2.0 / 8.0 + 1.5707963267948966;
        squidTentacles[i]->rotateAngleY = static_cast<float>(d);
    }
}

void ModelSquid::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f;
    (void)f1;
    (void)f3;
    (void)f4;
    (void)f5;
    for (int i = 0; i < 8; i++)
    {
        squidTentacles[i]->rotateAngleX = f2;
    }
}

void ModelSquid::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)entity;
    setRotationAngles(f, f1, f2, f3, f4, f5);
    squidBody->render(f5);
    for (int i = 0; i < 8; i++)
    {
        squidTentacles[i]->render(f5);
    }
}

} // namespace RevisionEngine

