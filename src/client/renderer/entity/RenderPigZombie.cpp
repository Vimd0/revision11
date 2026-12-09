#include "client/renderer/entity/RenderPigZombie.h"

#include "client/model/ModelBiped.h"
#include "client/model/ModelZombie.h"
#include "util/EnvironmentMode.h"

namespace RevisionEngine
{

RenderPigZombie::RenderPigZombie() : RenderBiped(new ModelZombie(), 0.5f), playerModel(new ModelBiped()), zombieModel(static_cast<ModelZombie*>(mainModel))
{
}

void RenderPigZombie::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    // Pocket renders the pigman through its player humanoid model.
    if (util::EnvironmentMode::isPocket())
    {
        mainModel = playerModel;
        modelBipedMain = playerModel;
    }
    else
    {
        mainModel = zombieModel;
        modelBipedMain = zombieModel;
    }
    RenderBiped::doRenderLiving(entityliving, d, d1, d2, f, f1);
}

} // namespace RevisionEngine
