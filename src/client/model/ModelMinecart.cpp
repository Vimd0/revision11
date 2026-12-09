#include "client/model/ModelMinecart.h"

#include "world/entity/Entity.h"
#include "client/model/ModelRenderer.h"

namespace RevisionEngine
{

ModelMinecart::ModelMinecart()
{
    sideModels[0] = new ModelRenderer(this, 0, 10);
    sideModels[1] = new ModelRenderer(this, 0, 0);
    sideModels[2] = new ModelRenderer(this, 0, 0);
    sideModels[3] = new ModelRenderer(this, 0, 0);
    sideModels[4] = new ModelRenderer(this, 0, 0);
    sideModels[5] = new ModelRenderer(this, 44, 10);
    float byte0 = 20;
    float byte1 = 8;
    float byte2 = 16;
    float byte3 = 4;
    sideModels[0]->addBox(-byte0 / 2, -byte2 / 2, -1.0f, static_cast<int>(byte0), static_cast<int>(byte2), 2, 0.0f);
    sideModels[0]->setRotationPoint(0.0f, 0 + byte3, 0.0f);
    sideModels[5]->addBox(-byte0 / 2 + 1, -byte2 / 2 + 1, -1.0f, static_cast<int>(byte0 - 2), static_cast<int>(byte2 - 2), 1, 0.0f);
    sideModels[5]->setRotationPoint(0.0f, 0 + byte3, 0.0f);
    sideModels[1]->addBox(-byte0 / 2 + 2, -byte1 - 1, -1.0f, static_cast<int>(byte0 - 4), static_cast<int>(byte1), 2, 0.0f);
    sideModels[1]->setRotationPoint(-byte0 / 2 + 1, 0 + byte3, 0.0f);
    sideModels[2]->addBox(-byte0 / 2 + 2, -byte1 - 1, -1.0f, static_cast<int>(byte0 - 4), static_cast<int>(byte1), 2, 0.0f);
    sideModels[2]->setRotationPoint(byte0 / 2 - 1, 0 + byte3, 0.0f);
    sideModels[3]->addBox(-byte0 / 2 + 2, -byte1 - 1, -1.0f, static_cast<int>(byte0 - 4), static_cast<int>(byte1), 2, 0.0f);
    sideModels[3]->setRotationPoint(0.0f, 0 + byte3, -byte2 / 2 + 1);
    sideModels[4]->addBox(-byte0 / 2 + 2, -byte1 - 1, -1.0f, static_cast<int>(byte0 - 4), static_cast<int>(byte1), 2, 0.0f);
    sideModels[4]->setRotationPoint(0.0f, 0 + byte3, byte2 / 2 - 1);
    sideModels[0]->rotateAngleX = 1.570796f;
    sideModels[1]->rotateAngleY = 4.712389f;
    sideModels[2]->rotateAngleY = 1.570796f;
    sideModels[3]->rotateAngleY = 3.141593f;
    sideModels[5]->rotateAngleX = -1.570796f;
}

void ModelMinecart::render(Entity*, float, float, float f2, float, float, float f5)
{
    sideModels[5]->rotationPointY = 4.0f - f2;
    for (int i = 0; i < 6; i++)
    {
        sideModels[i]->render(f5);
    }
}

void ModelMinecart::setRotationAngles(float, float, float, float, float, float)
{
}

} // namespace RevisionEngine

