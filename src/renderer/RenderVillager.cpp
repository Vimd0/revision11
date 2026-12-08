#include "renderer/RenderVillager.h"

#include "client/Minecraft.h"
#include "entity/EntityLiving.h"
#include "platform/GL.h"
#include "renderer/ModelVillager.h"
#include "util/GameSettings.h"

namespace RevisionEngine
{

RenderVillager::RenderVillager() : RenderLiving(new ModelVillager(0.0f), 0.5f)
{
}

int RenderVillager::shouldRenderPass(EntityLiving* entityliving, int i, float f)
{
    (void)entityliving;
    (void)i;
    (void)f;
    return -1;
}

void RenderVillager::preRenderCallback(EntityLiving* entityliving, float f)
{
    (void)entityliving;
    (void)f;
    // Restored hood.
    ModelVillager* modelvillager = static_cast<ModelVillager*>(mainModel);
    modelvillager->renderHood = client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->gameSettings != nullptr && client::Minecraft::theMinecraft->gameSettings->villagerHood;
    float f1 = 0.9375f;
    glScalef(f1, f1, f1);
}

} // namespace RevisionEngine
