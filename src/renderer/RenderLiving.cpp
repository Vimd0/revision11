#include "renderer/RenderLiving.h"

#include "platform/GL.h"
#include "client/Minecraft.h"
#include "entity/Entity.h"
#include "entity/EntityLiving.h"
#include "renderer/FontRenderer.h"
#include "renderer/ModelBase.h"
#include "renderer/OpenGlHelper.h"
#include "renderer/RenderEngine.h"
#include "renderer/RenderHelper.h"
#include "renderer/RenderManager.h"
#include "renderer/Tessellator.h"
#include "util/EnvironmentMode.h"
#include "util/GameSettings.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

RenderLiving::RenderLiving(ModelBase* modelbase, float f) : mainModel(modelbase), renderPassModel(nullptr)
{
    shadowSize = f;
}

void RenderLiving::setRenderPassModel(ModelBase* modelbase)
{
    renderPassModel = modelbase;
}

void RenderLiving::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    (void)f;
    glPushMatrix();
    glDisable(2884);
    mainModel->onGround = renderSwingProgress(entityliving, f1);
    if (renderPassModel != nullptr)
    {
        renderPassModel->onGround = mainModel->onGround;
    }
    mainModel->isRiding = entityliving->isRiding();
    if (renderPassModel != nullptr)
    {
        renderPassModel->isRiding = mainModel->isRiding;
    }
    mainModel->field_40301_k = entityliving->isChild();
    if (renderPassModel != nullptr)
    {
        renderPassModel->field_40301_k = mainModel->field_40301_k;
    }
    // Java wraps the following pose block in try/catch
    // (exception.printStackTrace()); the ported subset has no throwing calls,
    // so the guard is dropped.
    {
        float f2 = entityliving->prevRenderYawOffset + (entityliving->renderYawOffset - entityliving->prevRenderYawOffset) * f1;
        float f3 = entityliving->prevRotationYaw + (entityliving->rotationYaw - entityliving->prevRotationYaw) * f1;
        float f4 = entityliving->prevRotationPitch + (entityliving->rotationPitch - entityliving->prevRotationPitch) * f1;
        renderLivingAt(entityliving, d, d1, d2);
        float f5 = handleRotationFloat(entityliving, f1);
        rotateCorpse(entityliving, f5, f2, f1);
        float f6 = 0.0625f;
        glEnable(32826);
        glScalef(-1.0f, -1.0f, 1.0f);
        preRenderCallback(entityliving, f1);
        glTranslatef(0.0f, -24.0f * f6 - 0.0078125f, 0.0f);
        float f7 = entityliving->field_705_Q + (entityliving->field_704_R - entityliving->field_705_Q) * f1;
        float f8 = entityliving->field_703_S - entityliving->field_704_R * (1.0f - f1);
        if (entityliving->isChild())
        {
            f8 *= 3.0f;
        }
        if (f7 > 1.0f)
        {
            f7 = 1.0f;
        }
        glEnable(3008);
        mainModel->setLivingAnimations(entityliving, f8, f7, f1);
        renderModel(entityliving, f8, f7, f5, f3 - f2, f4, f6);
        for (int i = 0; i < 4; i++)
        {
            int j = shouldRenderPass(entityliving, i, f1);
            if (j <= 0)
            {
                continue;
            }
            renderPassModel->setLivingAnimations(entityliving, f8, f7, f1);
            renderPassModel->render(entityliving, f8, f7, f5, f3 - f2, f4, f6);
            if ((j & 0xf) == 0xf && !util::EnvironmentMode::isBeta())
            {
                float f10 = static_cast<float>(entityliving->ticksExisted) + f1;
                loadTexture("%blur%/misc/glint.png");
                // Console loads the %blur% glint texture with GL_LINEAR (soft sheen).
                renderManager->renderEngine->setBoundTextureFilter(false);
                glEnable(3042);
                float f12 = 0.5f;
                glColor4f(f12, f12, f12, 1.0f);
                glDepthFunc(514);
                glDepthMask(false);
                for (int i1 = 0; i1 < 2; i1++)
                {
                    glDisable(2896);
                    float f15 = 0.76f;
                    glColor4f(0.5f * f15, 0.25f * f15, 0.8f * f15, 1.0f);
                    glBlendFunc(768, 1);
                    glMatrixMode(5890);
                    glLoadIdentity();
                    float f17 = f10 * (0.001f + static_cast<float>(i1) * 0.003f) * 20.0f;
                    float f18 = 0.3333333f;
                    glScalef(f18, f18, f18);
                    glRotatef(30.0f - static_cast<float>(i1) * 60.0f, 0.0f, 0.0f, 1.0f);
                    glTranslatef(0.0f, f17, 0.0f);
                    glMatrixMode(5888);
                    renderPassModel->render(entityliving, f8, f7, f5, f3 - f2, f4, f6);
                }

                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                glMatrixMode(5890);
                glDepthMask(true);
                glLoadIdentity();
                glMatrixMode(5888);
                glEnable(2896);
                RenderHelper::restoreHudAlphaBlend();
                glDepthFunc(515);
            }
            RenderHelper::restoreHudAlphaBlend();
            glEnable(3008);
        }

        renderEquippedItems(entityliving, f1);
        float f9 = entityliving->getEntityBrightness(f1);
        int k = getColorMultiplier(entityliving, f9, f1);
        OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapEnabled);
        glDisable(3553);
        OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapDisabled);
        if ((k >> 24 & 0xff) > 0 || entityliving->hurtTime > 0 || entityliving->deathTime > 0)
        {
            glDisable(3553);
            glDisable(3008);
            glEnable(3042);
            glBlendFunc(770, 771);
            glDepthFunc(514);
            if (entityliving->hurtTime > 0 || entityliving->deathTime > 0)
            {
                glColor4f(f9, 0.0f, 0.0f, 0.4f);
                mainModel->render(entityliving, f8, f7, f5, f3 - f2, f4, f6);
                for (int l = 0; l < 4; l++)
                {
                    if (inheritRenderPass(entityliving, l, f1) >= 0)
                    {
                        glColor4f(f9, 0.0f, 0.0f, 0.4f);
                        renderPassModel->render(entityliving, f8, f7, f5, f3 - f2, f4, f6);
                    }
                }
            }
            if ((k >> 24 & 0xff) > 0)
            {
                float f11 = static_cast<float>(k >> 16 & 0xff) / 255.0f;
                float f13 = static_cast<float>(k >> 8 & 0xff) / 255.0f;
                float f14 = static_cast<float>(k & 0xff) / 255.0f;
                float f16 = static_cast<float>(k >> 24 & 0xff) / 255.0f;
                glColor4f(f11, f13, f14, f16);
                mainModel->render(entityliving, f8, f7, f5, f3 - f2, f4, f6);
                for (int j1 = 0; j1 < 4; j1++)
                {
                    if (inheritRenderPass(entityliving, j1, f1) >= 0)
                    {
                        glColor4f(f11, f13, f14, f16);
                        renderPassModel->render(entityliving, f8, f7, f5, f3 - f2, f4, f6);
                    }
                }
            }
            glDepthFunc(515);
            RenderHelper::restoreHudAlphaBlend();
            glEnable(3008);
            glEnable(3553);
        }
        glDisable(32826);
    }
    OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapEnabled);
    glEnable(3553);
    OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapDisabled);
    glEnable(2884);
    glPopMatrix();
    passSpecialRender(entityliving, d, d1, d2);
}

void RenderLiving::renderModel(EntityLiving* entityliving, float f, float f1, float f2, float f3, float f4, float f5)
{
    // Downloadable-skin path not ported; loadTexture binds the normal
    // entity texture, matching Java's fallback for non-downloadable skins.
    loadTexture(entityliving->getEntityTexture());
    mainModel->render(entityliving, f, f1, f2, f3, f4, f5);
}

void RenderLiving::renderLivingAt(EntityLiving* entityliving, double d, double d1, double d2)
{
    (void)entityliving;
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
}

void RenderLiving::rotateCorpse(EntityLiving* entityliving, float f, float f1, float f2)
{
    (void)f;
    glRotatef(180.0f - f1, 0.0f, 1.0f, 0.0f);
    if (entityliving->deathTime > 0)
    {
        float f3 = (((static_cast<float>(entityliving->deathTime) + f2) - 1.0f) / 20.0f) * 1.6f;
        f3 = RevisionEngine::util::MathHelper::sqrt_float(f3);
        if (f3 > 1.0f)
        {
            f3 = 1.0f;
        }
        glRotatef(f3 * getDeathMaxRotation(entityliving), 0.0f, 0.0f, 1.0f);
    }
}

float RenderLiving::renderSwingProgress(EntityLiving* entityliving, float f)
{
    return entityliving->getSwingProgress(f);
}

float RenderLiving::handleRotationFloat(EntityLiving* entityliving, float f)
{
    return static_cast<float>(entityliving->ticksExisted) + f;
}

void RenderLiving::renderEquippedItems(EntityLiving* entityliving, float f)
{
    (void)entityliving;
    (void)f;
}

int RenderLiving::inheritRenderPass(EntityLiving* entityliving, int i, float f)
{
    return shouldRenderPass(entityliving, i, f);
}

int RenderLiving::shouldRenderPass(EntityLiving* entityliving, int i, float f)
{
    (void)entityliving;
    (void)i;
    (void)f;
    return -1;
}

float RenderLiving::getDeathMaxRotation(EntityLiving* entityliving)
{
    (void)entityliving;
    return 90.0f;
}

int RenderLiving::getColorMultiplier(EntityLiving* entityliving, float f, float f1)
{
    (void)entityliving;
    (void)f;
    (void)f1;
    return 0;
}

void RenderLiving::preRenderCallback(EntityLiving* entityliving, float f)
{
    (void)entityliving;
    (void)f;
}

void RenderLiving::passSpecialRender(EntityLiving* entityliving, double d, double d1, double d2)
{
    (void)entityliving;
    (void)d;
    (void)d1;
    (void)d2;
    if (!client::Minecraft::isDebugInfoEnabled())
    {
        // Java: `if (!Minecraft.isDebugInfoEnabled());`
    }
}

void RenderLiving::renderLivingLabel(EntityLiving* entityliving, const std::string& s, double d, double d1, double d2, int i)
{
    float f = entityliving->getDistanceToEntity(renderManager->livingPlayer);
    if (f > static_cast<float>(i))
    {
        return;
    }
    FontRenderer* fontrenderer = getFontRendererFromRenderManager();
    float f1 = 1.6f;
    float f2 = 0.01666667f * f1;
    glPushMatrix();
    glTranslatef(static_cast<float>(d) + 0.0f, static_cast<float>(d1) + 2.3f, static_cast<float>(d2));
    glNormal3f(0.0f, 1.0f, 0.0f);
    glRotatef(-renderManager->playerViewY, 0.0f, 1.0f, 0.0f);
    glRotatef(renderManager->playerViewX, 1.0f, 0.0f, 0.0f);
    glScalef(-f2, -f2, f2);
    glDisable(2896);
    glDepthMask(false);
    glDisable(2929);
    glEnable(3042);
    glBlendFunc(770, 771);
    Tessellator& tessellator = Tessellator::instance;
    int byte0 = 0;
    if (s == "deadmau5")
    {
        byte0 = -10;
    }
    glDisable(3553);
    tessellator.startDrawingQuads();
    int j = fontrenderer->getStringWidth(s) / 2;
    tessellator.setColorRGBA_F(0.0f, 0.0f, 0.0f, 0.25f);
    tessellator.addVertex(-j - 1, -1 + byte0, 0.0);
    tessellator.addVertex(-j - 1, 8 + byte0, 0.0);
    tessellator.addVertex(j + 1, 8 + byte0, 0.0);
    tessellator.addVertex(j + 1, -1 + byte0, 0.0);
    tessellator.draw();
    glEnable(3553);
    fontrenderer->drawString(s, -fontrenderer->getStringWidth(s) / 2, byte0, 0x20ffffff);
    glEnable(2929);
    glDepthMask(true);
    fontrenderer->drawString(s, -fontrenderer->getStringWidth(s) / 2, byte0, -1);
    glEnable(2896);
    glDisable(3042);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void RenderLiving::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    doRenderLiving(static_cast<EntityLiving*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine

