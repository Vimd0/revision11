#include "client/model/ModelBoat.h"

#include "world/entity/Entity.h"
#include "client/model/ModelRenderer.h"

namespace RevisionEngine
{

ModelBoat::ModelBoat()
{
    boatSides[0] = new ModelRenderer(this, 0, 8);
    boatSides[1] = new ModelRenderer(this, 0, 0);
    boatSides[2] = new ModelRenderer(this, 0, 0);
    boatSides[3] = new ModelRenderer(this, 0, 0);
    boatSides[4] = new ModelRenderer(this, 0, 0);
    float byte0 = 24;
    float byte1 = 6;
    float byte2 = 20;
    float byte3 = 4;
    boatSides[0]->addBox(-byte0 / 2, -byte2 / 2 + 2, -3.0f, static_cast<int>(byte0), static_cast<int>(byte2 - 4), 4, 0.0f);
    boatSides[0]->setRotationPoint(0.0f, 0 + byte3, 0.0f);
    boatSides[1]->addBox(-byte0 / 2 + 2, -byte1 - 1, -1.0f, static_cast<int>(byte0 - 4), static_cast<int>(byte1), 2, 0.0f);
    boatSides[1]->setRotationPoint(-byte0 / 2 + 1, 0 + byte3, 0.0f);
    boatSides[2]->addBox(-byte0 / 2 + 2, -byte1 - 1, -1.0f, static_cast<int>(byte0 - 4), static_cast<int>(byte1), 2, 0.0f);
    boatSides[2]->setRotationPoint(byte0 / 2 - 1, 0 + byte3, 0.0f);
    boatSides[3]->addBox(-byte0 / 2 + 2, -byte1 - 1, -1.0f, static_cast<int>(byte0 - 4), static_cast<int>(byte1), 2, 0.0f);
    boatSides[3]->setRotationPoint(0.0f, 0 + byte3, -byte2 / 2 + 1);
    boatSides[4]->addBox(-byte0 / 2 + 2, -byte1 - 1, -1.0f, static_cast<int>(byte0 - 4), static_cast<int>(byte1), 2, 0.0f);
    boatSides[4]->setRotationPoint(0.0f, 0 + byte3, byte2 / 2 - 1);
    boatSides[0]->rotateAngleX = 1.570796f;
    boatSides[1]->rotateAngleY = 4.712389f;
    boatSides[2]->rotateAngleY = 1.570796f;
    boatSides[3]->rotateAngleY = 3.141593f;
}

void ModelBoat::render(Entity*, float, float, float, float, float, float f5)
{
    for (int i = 0; i < 5; i++)
    {
        boatSides[i]->render(f5);
    }
}

void ModelBoat::setRotationAngles(float, float, float, float, float, float)
{
}

} // namespace RevisionEngine

