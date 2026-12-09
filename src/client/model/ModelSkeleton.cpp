#include "client/model/ModelSkeleton.h"

#include "client/model/ModelRenderer.h"
#include "util/EnvironmentMode.h"

namespace RevisionEngine
{

ModelSkeleton::ModelSkeleton()
{
    const float f = 0.0f;
    // The thin limb renderers replace the biped ones built by the
    // ModelBiped super constructor; the originals are discarded.
    bipedRightArm = new ModelRenderer(this, 40, 16);
    bipedRightArm->addBox(-1.0f, -2.0f, -1.0f, 2, 12, 2, f);
    bipedRightArm->setRotationPoint(-5.0f, 2.0f, 0.0f);
    bipedLeftArm = new ModelRenderer(this, 40, 16);
    bipedLeftArm->mirror = true;
    bipedLeftArm->addBox(-1.0f, -2.0f, -1.0f, 2, 12, 2, f);
    bipedLeftArm->setRotationPoint(5.0f, 2.0f, 0.0f);
    bipedRightLeg = new ModelRenderer(this, 0, 16);
    bipedRightLeg->addBox(-1.0f, 0.0f, -1.0f, 2, 12, 2, f);
    bipedRightLeg->setRotationPoint(-2.0f, 12.0f, 0.0f);
    bipedLeftLeg = new ModelRenderer(this, 0, 16);
    bipedLeftLeg->mirror = true;
    bipedLeftLeg->addBox(-1.0f, 0.0f, -1.0f, 2, 12, 2, f);
    bipedLeftLeg->setRotationPoint(2.0f, 12.0f, 0.0f);
}

void ModelSkeleton::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    // Pocket skeletons always draw the bow, even when they are not using it.
    if (util::EnvironmentMode::isPocket())
    {
        aimedBow = true;
    }
    ModelZombie::setRotationAngles(f, f1, f2, f3, f4, f5);
}

} // namespace RevisionEngine

