#include "renderer/RenderVillager.h"

#include "client/Minecraft.h"
#include "entity/EntityLiving.h"
#include "platform/GL.h"
#include "renderer/ModelBiped.h"
#include "renderer/ModelVillager.h"
#include "util/EnvironmentMode.h"
#include "util/GameSettings.h"

namespace RevisionEngine
{

RenderVillager::RenderVillager() : RenderLiving(new ModelVillager(0.0f), 0.5f), modelBiped(new ModelBiped(0.0f))
{
}

void RenderVillager::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    if (!util::EnvironmentMode::isBeta())
    {
        RenderLiving::doRenderLiving(entityliving, d, d1, d2, f, f1);
        return;
    }
    // Beta renders villagers with the player humanoid model;
    // all professions share the pigman texture.
    ModelBase* savedModel = mainModel;
    mainModel = modelBiped;
    RenderLiving::doRenderLiving(entityliving, d, d1, d2, f, f1);
    mainModel = savedModel;
}

void RenderVillager::renderModel(EntityLiving* entityliving, float f, float f1, float f2, float f3, float f4, float f5)
{
    if (util::EnvironmentMode::isBeta())
    {
        loadTexture("/mob/pigman.png");
        mainModel->render(entityliving, f, f1, f2, f3, f4, f5);
        return;
    }
    RenderLiving::renderModel(entityliving, f, f1, f2, f3, f4, f5);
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
    if (util::EnvironmentMode::isBeta())
    {
        // The beta villager is an ordinary mob: it keeps the global mob scale
        // (1.0) instead of borrowing the player renderer's 15/16 shrink.
        return;
    }
    // Restored hood.
    ModelVillager* modelvillager = static_cast<ModelVillager*>(mainModel);
    modelvillager->renderHood = client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->gameSettings != nullptr && client::Minecraft::theMinecraft->gameSettings->villagerHood;
    float f1 = 0.9375f;
    glScalef(f1, f1, f1);
}

} // namespace RevisionEngine
