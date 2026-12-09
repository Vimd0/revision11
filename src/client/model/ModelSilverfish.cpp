#include "client/model/ModelSilverfish.h"

#include "world/entity/Entity.h"
#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

const int ModelSilverfish::silverfishBoxLength[7][3] = {
    {3, 2, 2},
    {4, 3, 2},
    {6, 4, 3},
    {3, 3, 3},
    {2, 2, 3},
    {2, 1, 2},
    {1, 1, 2}
};

const int ModelSilverfish::silverfishTexturePositions[7][2] = {
    {0, 0},
    {0, 4},
    {0, 9},
    {0, 16},
    {0, 22},
    {11, 0},
    {13, 4}
};

ModelSilverfish::ModelSilverfish()
{
    float f = -3.5f;
    for (int i = 0; i < 7; i++)
    {
        silverfishBodyParts[i] = new ModelRenderer(this, silverfishTexturePositions[i][0], silverfishTexturePositions[i][1]);
        silverfishBodyParts[i]->addBox(static_cast<float>(silverfishBoxLength[i][0]) * -0.5f, 0.0f, static_cast<float>(silverfishBoxLength[i][2]) * -0.5f, silverfishBoxLength[i][0], silverfishBoxLength[i][1], silverfishBoxLength[i][2]);
        silverfishBodyParts[i]->setRotationPoint(0.0f, static_cast<float>(24 - silverfishBoxLength[i][1]), f);
        field_35399_c[i] = f;
        if (i < 6)
        {
            f += static_cast<float>(silverfishBoxLength[i][2] + silverfishBoxLength[i + 1][2]) * 0.5f;
        }
    }

    silverfishWings[0] = new ModelRenderer(this, 20, 0);
    silverfishWings[0]->addBox(-5.0f, 0.0f, static_cast<float>(silverfishBoxLength[2][2]) * -0.5f, 10, 8, silverfishBoxLength[2][2]);
    silverfishWings[0]->setRotationPoint(0.0f, 16.0f, field_35399_c[2]);
    silverfishWings[1] = new ModelRenderer(this, 20, 11);
    silverfishWings[1]->addBox(-3.0f, 0.0f, static_cast<float>(silverfishBoxLength[4][2]) * -0.5f, 6, 4, silverfishBoxLength[4][2]);
    silverfishWings[1]->setRotationPoint(0.0f, 20.0f, field_35399_c[4]);
    silverfishWings[2] = new ModelRenderer(this, 20, 18);
    silverfishWings[2]->addBox(-3.0f, 0.0f, static_cast<float>(silverfishBoxLength[4][2]) * -0.5f, 6, 5, silverfishBoxLength[1][2]);
    silverfishWings[2]->setRotationPoint(0.0f, 19.0f, field_35399_c[1]);
}

void ModelSilverfish::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)entity;
    setRotationAngles(f, f1, f2, f3, f4, f5);
    for (int i = 0; i < 7; i++)
    {
        silverfishBodyParts[i]->render(f5);
    }

    for (int j = 0; j < 3; j++)
    {
        silverfishWings[j]->render(f5);
    }
}

void ModelSilverfish::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f;
    (void)f1;
    (void)f3;
    (void)f4;
    (void)f5;
    for (int i = 0; i < 7; i++)
    {
        silverfishBodyParts[i]->rotateAngleY = MathHelper::cos(f2 * 0.9f + static_cast<float>(i) * 0.15f * 3.141593f) * 3.141593f * 0.05f * static_cast<float>(1 + MathHelper::abs(i - 2));
        silverfishBodyParts[i]->rotationPointX = MathHelper::sin(f2 * 0.9f + static_cast<float>(i) * 0.15f * 3.141593f) * 3.141593f * 0.2f * static_cast<float>(MathHelper::abs(i - 2));
    }

    silverfishWings[0]->rotateAngleY = silverfishBodyParts[2]->rotateAngleY;
    silverfishWings[1]->rotateAngleY = silverfishBodyParts[4]->rotateAngleY;
    silverfishWings[1]->rotationPointX = silverfishBodyParts[4]->rotationPointX;
    silverfishWings[2]->rotateAngleY = silverfishBodyParts[1]->rotateAngleY;
    silverfishWings[2]->rotationPointX = silverfishBodyParts[1]->rotationPointX;
}

} // namespace RevisionEngine

