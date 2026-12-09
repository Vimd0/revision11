#include "client/model/ModelZombie.h"

#include "client/model/ModelRenderer.h"
#include "util/EnvironmentMode.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

ModelZombie::ModelZombie() : ModelBiped()
{
}

void ModelZombie::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    ModelBiped::setRotationAngles(f, f1, f2, f3, f4, f5);
    // Pocket sets the held right arm for any carried item,
    // which makes ModelZombie skip the stretched pose and use the player arm hold.
    // The Java and Beta pipelines keep the arm-up pose while holding, so
    // the held item and the monster swing ride on the outstretched arms.
    if (aimedBow)
    {
        return;
    }
    if (util::EnvironmentMode::isPocket() && (heldItemLeft != 0 || heldItemRight != 0))
    {
        return;
    }
    const float f6 = MathHelper::sin(onGround * 3.141593f);
    const float f7 = MathHelper::sin((1.0f - (1.0f - onGround) * (1.0f - onGround)) * 3.141593f);
    bipedRightArm->rotateAngleZ = 0.0f;
    bipedLeftArm->rotateAngleZ = 0.0f;
    bipedRightArm->rotateAngleY = -(0.1f - f6 * 0.6f);
    bipedLeftArm->rotateAngleY = 0.1f - f6 * 0.6f;
    bipedRightArm->rotateAngleX = -1.570796f;
    bipedLeftArm->rotateAngleX = -1.570796f;
    bipedRightArm->rotateAngleX -= f6 * 1.2f - f7 * 0.4f;
    bipedLeftArm->rotateAngleX -= f6 * 1.2f - f7 * 0.4f;
    bipedRightArm->rotateAngleZ += MathHelper::cos(f2 * 0.09f) * 0.05f + 0.05f;
    bipedLeftArm->rotateAngleZ -= MathHelper::cos(f2 * 0.09f) * 0.05f + 0.05f;
    bipedRightArm->rotateAngleX += MathHelper::sin(f2 * 0.067f) * 0.05f;
    bipedLeftArm->rotateAngleX -= MathHelper::sin(f2 * 0.067f) * 0.05f;
}

} // namespace RevisionEngine

