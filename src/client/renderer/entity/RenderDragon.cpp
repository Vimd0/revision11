#include "client/renderer/entity/RenderDragon.h"

#include "platform/GL.h"
#include "world/entity/monster/EntityDragon.h"
#include "world/entity/EntityEnderCrystal.h"
#include "world/entity/EntityLiving.h"
#include "client/model/ModelDragon.h"
#include "client/renderer/OpenGlHelper.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/renderer/Tessellator.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cmath>

namespace RevisionEngine
{

EntityDragon* RenderDragon::entityDragon = nullptr;
int RenderDragon::field_40284_d = 0;

RenderDragon::RenderDragon() : RenderLiving(new ModelDragon(0.0f), 0.5f)
{
    modelDragon = static_cast<ModelDragon*>(mainModel);
    setRenderPassModel(mainModel);
}

void RenderDragon::rotateDragonBody(EntityDragon* entitydragon, float f, float f1, float f2)
{
    (void)f;
    (void)f1;
    double a7[3];
    double a5[3];
    double a10[3];
    entitydragon->func_40160_a(7, f2, a7);
    entitydragon->func_40160_a(5, f2, a5);
    entitydragon->func_40160_a(10, f2, a10);
    float f3 = (float)a7[0];
    float f4 = (float)(a5[1] - a10[1]);
    glRotatef(-f3, 0.0f, 1.0f, 0.0f);
    glRotatef(f4 * 10.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, 1.0f);
    if (entitydragon->deathTime > 0)
    {
        float f5 = ((((float)entitydragon->deathTime + f2) - 1.0f) / 20.0f) * 1.6f;
        f5 = RevisionEngine::util::MathHelper::sqrt_float(f5);
        if (f5 > 1.0f)
        {
            f5 = 1.0f;
        }
        glRotatef(f5 * getDeathMaxRotation(entitydragon), 0.0f, 0.0f, 1.0f);
    }
}

void RenderDragon::func_40280_a(EntityDragon* entitydragon, float f, float f1, float f2, float f3, float f4, float f5)
{
    if (entitydragon->field_40178_aA > 0)
    {
        float f6 = (float)entitydragon->field_40178_aA / 200.0f;
        glDepthFunc(515);
        glEnable(3008);
        glAlphaFunc(516, f6);
        std::string shuffle = "/mob/enderdragon/shuffle.png";
        loadDownloadableImageTexture(entitydragon->skinUrl, &shuffle);
        loadTexture(shuffle);
        mainModel->render(entitydragon, f, f1, f2, f3, f4, f5);
        glAlphaFunc(516, 0.1f);
        glDepthFunc(514);
    }
    std::string tex = entitydragon->getEntityTexture();
    loadDownloadableImageTexture(entitydragon->skinUrl, &tex);
    loadTexture(tex);
    mainModel->render(entitydragon, f, f1, f2, f3, f4, f5);
    if (entitydragon->hurtTime > 0)
    {
        glDepthFunc(514);
        glDisable(3553);
        glEnable(3042);
        glBlendFunc(770, 771);
        glColor4f(1.0f, 0.0f, 0.0f, 0.5f);
        mainModel->render(entitydragon, f, f1, f2, f3, f4, f5);
        glEnable(3553);
        glDisable(3042);
        glDepthFunc(515);
    }
}

void RenderDragon::renderDragon(EntityDragon* entitydragon, double d, double d1, double d2, float f, float f1)
{
    entityDragon = entitydragon;
    if (field_40284_d != 4)
    {
        mainModel = new ModelDragon(0.0f);
        modelDragon = static_cast<ModelDragon*>(mainModel);
        setRenderPassModel(mainModel);
        field_40284_d = 4;
    }
    RenderLiving::doRenderLiving(entitydragon, d, d1, d2, f, f1);
    if (entitydragon->healingEnderCrystal != nullptr)
    {
        float f2 = (float)entitydragon->healingEnderCrystal->field_41032_a + f1;
        float f3 = RevisionEngine::util::MathHelper::sin(f2 * 0.2f) / 2.0f + 0.5f;
        f3 = (f3 * f3 + f3) * 0.2f;
        float f4 = (float)(entitydragon->healingEnderCrystal->posX - entitydragon->posX - (entitydragon->prevPosX - entitydragon->posX) * (double)(1.0f - f1));
        float f5 = (float)(((double)f3 + entitydragon->healingEnderCrystal->posY) - 1.0 - entitydragon->posY - (entitydragon->prevPosY - entitydragon->posY) * (double)(1.0f - f1));
        float f6 = (float)(entitydragon->healingEnderCrystal->posZ - entitydragon->posZ - (entitydragon->prevPosZ - entitydragon->posZ) * (double)(1.0f - f1));
        float f7 = RevisionEngine::util::MathHelper::sqrt_float(f4 * f4 + f6 * f6);
        float f8 = RevisionEngine::util::MathHelper::sqrt_float(f4 * f4 + f5 * f5 + f6 * f6);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glPushMatrix();
        glTranslatef((float)d, (float)d1 + 2.0f, (float)d2);
        glRotatef(((float)(-RevisionEngine::util::MathHelper::atan2(f6, f4)) * 180.0f) / 3.141593f - 90.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(((float)(-RevisionEngine::util::MathHelper::atan2(f7, f5)) * 180.0f) / 3.141593f - 90.0f, 1.0f, 0.0f, 0.0f);
        static float beamRotation = 0.0f;
        glRotatef(beamRotation, 0.0f, 0.0f, 1.0f);
        beamRotation += 0.5f;
        if (beamRotation >= 360.0f)
        {
            beamRotation = 0.0f;
        }
        Tessellator* tessellator = &Tessellator::instance;
        RenderHelper::disableStandardItemLighting();
        glDisable(2884);
        glEnable(3042);
        // (SRC_ALPHA, DST_ALPHA) as on Console. The window's pixel format has no
        // alpha channel, so the destination factor reads as 1 and the blend is effectively additive.
        glBlendFunc(770, 772);
        // Console draws the beam with no brightness modulation and has no Java-style
        // lightmap stage, so the beam is its raw texture colour.
        // Turn the stage off for the beam and restore it
        // afterwards so the following passes keep their lightmap.
        OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapEnabled);
        glDisable(3553);
        OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapDisabled);
        loadTexture("/mob/enderdragon/beam.png");
        glShadeModel(7425);
        float f9 = 0.0f - ((float)entitydragon->ticksExisted + f1) * 0.005f;
        float f10 = RevisionEngine::util::MathHelper::sqrt_float(f4 * f4 + f5 * f5 + f6 * f6) / 32.0f - ((float)entitydragon->ticksExisted + f1) * 0.005f;
        tessellator->startDrawing(5);
        int i = 8;
        for (int j = 0; j <= i; j++)
        {
            float f11 = RevisionEngine::util::MathHelper::sin(((float)(j % i) * 3.141593f * 2.0f) / (float)i) * 0.75f;
            float f12 = RevisionEngine::util::MathHelper::cos(((float)(j % i) * 3.141593f * 2.0f) / (float)i) * 0.75f;
            float f13 = ((float)(j % i) * 1.0f) / (float)i;
            tessellator->setColorOpaque_I(0xffffff);
            tessellator->addVertexWithUV(f11 * 0.2f, f12 * 0.2f, 0.0, f13, f10);
            tessellator->setColorOpaque_I(0xffffff);
            tessellator->addVertexWithUV(f11, f12, f8, f13, f9);
        }

        tessellator->draw();
        OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapEnabled);
        glEnable(3553);
        OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapDisabled);
        glEnable(2884);
        glShadeModel(7424);
        glDisable(3042);
        RenderHelper::enableStandardItemLighting(renderManager->options->entityShading);
        glPopMatrix();
    }
}

void RenderDragon::renderDragonDying(EntityDragon* entitydragon, float f)
{
    RenderLiving::renderEquippedItems(entitydragon, f);
    Tessellator* tessellator = &Tessellator::instance;
    if (entitydragon->field_40178_aA > 0)
    {
        RenderHelper::disableStandardItemLighting();
        float f1 = ((float)entitydragon->field_40178_aA + f) / 200.0f;
        float f2 = 0.0f;
        if (f1 > 0.8f)
        {
            f2 = (f1 - 0.8f) / 0.2f;
        }
        RevisionEngine::util::Random random(432L);
        glDisable(3553);
        glShadeModel(7425);
        glEnable(3042);
        glBlendFunc(770, 1);
        glDisable(3008);
        glEnable(2884);
        glDepthMask(false);
        glPushMatrix();
        glTranslatef(0.0f, -1.0f, -2.0f);
        for (int i = 0; (float)i < ((f1 + f1 * f1) / 2.0f) * 60.0f; i++)
        {
            glRotatef(random.nextFloat() * 360.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(random.nextFloat() * 360.0f, 0.0f, 1.0f, 0.0f);
            glRotatef(random.nextFloat() * 360.0f, 0.0f, 0.0f, 1.0f);
            glRotatef(random.nextFloat() * 360.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(random.nextFloat() * 360.0f, 0.0f, 1.0f, 0.0f);
            glRotatef(random.nextFloat() * 360.0f + f1 * 90.0f, 0.0f, 0.0f, 1.0f);
            tessellator->startDrawing(6);
            float f3 = random.nextFloat() * 20.0f + 5.0f + f2 * 10.0f;
            float f4 = random.nextFloat() * 2.0f + 1.0f + f2 * 2.0f;
            tessellator->setColorRGBA_I(0xffffff, (int)(255.0f * (1.0f - f2)));
            tessellator->addVertex(0.0, 0.0, 0.0);
            tessellator->setColorRGBA_I(0xff00ff, 0);
            tessellator->addVertex(-0.86599999999999999 * (double)f4, f3, -0.5f * f4);
            tessellator->addVertex(0.86599999999999999 * (double)f4, f3, -0.5f * f4);
            tessellator->addVertex(0.0, f3, 1.0f * f4);
            tessellator->addVertex(-0.86599999999999999 * (double)f4, f3, -0.5f * f4);
            tessellator->draw();
        }

        glPopMatrix();
        glDepthMask(true);
        glDisable(2884);
        glDisable(3042);
        glShadeModel(7424);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glEnable(3553);
        glEnable(3008);
        RenderHelper::enableStandardItemLighting(renderManager->options->entityShading);
    }
}

int RenderDragon::func_40283_a(EntityDragon* entitydragon, int i, float f)
{
    (void)entitydragon;
    (void)f;
    if (i == 1)
    {
        glDepthFunc(515);
    }
    if (i != 0)
    {
        return -1;
    }
    else
    {
        loadTexture("/mob/enderdragon/ender_eyes.png");
        float f1 = 1.0f;
        glEnable(3042);
        glDisable(3008);
        glBlendFunc(1, 1);
        glDisable(2896);
        glDepthFunc(514);
        int j = 61680;
        int k = j % 0x10000;
        int l = j / 0x10000;
        OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, (float)k / 1.0f, (float)l / 1.0f);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glEnable(2896);
        glColor4f(1.0f, 1.0f, 1.0f, f1);
        return 1;
    }
}

// ctor parameter is the shadow size only, so the base empty hook is used.

int RenderDragon::shouldRenderPass(EntityLiving* entityliving, int pass, float f)
{
    return func_40283_a(static_cast<EntityDragon*>(entityliving), pass, f);
}

void RenderDragon::renderEquippedItems(EntityLiving* entityliving, float f)
{
    renderDragonDying(static_cast<EntityDragon*>(entityliving), f);
}

void RenderDragon::rotateCorpse(EntityLiving* entityliving, float f, float f1, float f2)
{
    rotateDragonBody(static_cast<EntityDragon*>(entityliving), f, f1, f2);
}

void RenderDragon::renderModel(EntityLiving* entityliving, float f, float f1, float f2, float f3, float f4, float f5)
{
    func_40280_a(static_cast<EntityDragon*>(entityliving), f, f1, f2, f3, f4, f5);
}

void RenderDragon::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    renderDragon(static_cast<EntityDragon*>(entityliving), d, d1, d2, f, f1);
}

void RenderDragon::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    renderDragon(static_cast<EntityDragon*>(entity), d, d1, d2, f, f1);
}

float RenderDragon::getDeathMaxRotation(EntityLiving* entityliving)
{
    (void)entityliving;
    return 90.0f;
}

} // namespace RevisionEngine

