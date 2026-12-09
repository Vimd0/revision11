#include "client/renderer/entity/RenderEnderman.h"

#include "platform/GL.h"
#include "world/entity/monster/EntityEnderman.h"
#include "client/model/ModelEnderman.h"
#include "client/renderer/OpenGlHelper.h"
#include "client/renderer/RenderBlocks.h"
#include "util/EnvironmentMode.h"
#include "world/level/World.h"

namespace RevisionEngine
{

RenderEnderman::RenderEnderman() : RenderLiving(new ModelEnderman(), 0.5f), rnd()
{
    endermanModel = static_cast<ModelEnderman*>(mainModel);
    setRenderPassModel(endermanModel);
}

void RenderEnderman::renderEnderman(EntityEnderman* entityenderman, double d, double d1, double d2, float f, float f1)
{
    endermanModel->isCarrying = entityenderman->getCarriedBlock() != nullptr;
    endermanModel->isAttacking = entityenderman->isAttacking;
    if (entityenderman->isAttacking)
    {
        double d3 = 0.02;
        d += rnd.nextGaussian() * d3;
        d2 += rnd.nextGaussian() * d3;
    }
    RenderLiving::doRenderLiving(entityenderman, d, d1, d2, f, f1);
}

void RenderEnderman::renderCarrying(EntityEnderman* entityenderman, float f)
{
    RenderLiving::renderEquippedItems(entityenderman, f);
    if (entityenderman->getCarriedBlock() != nullptr)
    {
        glEnable(32826);
        glPushMatrix();
        float f1 = 0.5f;
        glTranslatef(0.0f, 0.6875f, -0.75f);
        f1 *= 1.0f;
        glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        glScalef(f1, -f1, f1);
        int i = entityenderman->getEntityBrightnessForRender(f);
        int j = i % 0x10000;
        int k = i / 0x10000;
        OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, (float)j / 1.0f, (float)k / 1.0f);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        loadTexture("/terrain.png");
        renderBlocks->renderBlockAsItem(entityenderman->getCarriedBlock(), entityenderman->getCarryingData(), 1.0f);
        glPopMatrix();
        glDisable(32826);
    }
}

int RenderEnderman::renderEyes(EntityEnderman* entityenderman, int i, float f)
{
    (void)entityenderman;
    (void)f;
    if (i != 0)
    {
        return -1;
    }
    const bool betaEyes = util::EnvironmentMode::isBeta() || util::EnvironmentMode::isBetaTerrain();
    loadTexture(betaEyes ? "/patches/enderman_eyes.png" : "/mob/enderman_eyes.png");
    float f1 = 1.0f;
    glEnable(3042);
    glDisable(3008);
    glBlendFunc(1, 1);
    glDisable(2896);
    int j = 61680;
    int k = j % 0x10000;
    int l = j / 0x10000;
    OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, (float)k / 1.0f, (float)l / 1.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(2896);
    glColor4f(1.0f, 1.0f, 1.0f, f1);
    return 1;
}

void RenderEnderman::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    renderEnderman(static_cast<EntityEnderman*>(entity), d, d1, d2, f, f1);
}

void RenderEnderman::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    renderEnderman(static_cast<EntityEnderman*>(entityliving), d, d1, d2, f, f1);
}

void RenderEnderman::renderEquippedItems(EntityLiving* entityliving, float f)
{
    renderCarrying(static_cast<EntityEnderman*>(entityliving), f);
}

int RenderEnderman::shouldRenderPass(EntityLiving* entityliving, int i, float f)
{
    return renderEyes(static_cast<EntityEnderman*>(entityliving), i, f);
}

} // namespace RevisionEngine
