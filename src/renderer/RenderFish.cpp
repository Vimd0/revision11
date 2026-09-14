#include "renderer/RenderFish.h"

#include "platform/GL.h"
#include "entity/Entity.h"
#include "entity/EntityFishHook.h"
#include "entity/EntityLiving.h"
#include "entity/EntityPlayer.h"
#include "renderer/RenderManager.h"
#include "renderer/Tessellator.h"
#include "util/GameSettings.h"
#include "util/MathHelper.h"
#include "util/Vec3D.h"

namespace RevisionEngine
{

RenderFish::RenderFish()
{
}

void RenderFish::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    doRenderFishHook(dynamic_cast<EntityFishHook*>(entity), d, d1, d2, f, f1);
}

void RenderFish::doRenderFishHook(EntityFishHook* entityfishhook, double d, double d1, double d2, float f, float f1)
{
    (void)f;
    if (entityfishhook == nullptr)
    {
        return;
    }
    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    glEnable(32826);
    glScalef(0.5f, 0.5f, 0.5f);
    int i = 1;
    int byte0 = 2;
    loadTexture("/particles.png");
    Tessellator& tessellator = Tessellator::instance;
    float f2 = static_cast<float>(i * 8 + 0) / 128.0f;
    float f3 = static_cast<float>(i * 8 + 8) / 128.0f;
    float f4 = static_cast<float>(byte0 * 8 + 0) / 128.0f;
    float f5 = static_cast<float>(byte0 * 8 + 8) / 128.0f;
    float f6 = 1.0f;
    float f7 = 0.5f;
    float f8 = 0.5f;
    glRotatef(180.0f - renderManager->playerViewY, 0.0f, 1.0f, 0.0f);
    glRotatef(-renderManager->playerViewX, 1.0f, 0.0f, 0.0f);
    tessellator.startDrawingQuads();
    tessellator.setNormal(0.0f, 1.0f, 0.0f);
    tessellator.addVertexWithUV(0.0f - f7, 0.0f - f8, 0.0, f2, f5);
    tessellator.addVertexWithUV(f6 - f7, 0.0f - f8, 0.0, f3, f5);
    tessellator.addVertexWithUV(f6 - f7, 1.0f - f8, 0.0, f3, f4);
    tessellator.addVertexWithUV(0.0f - f7, 1.0f - f8, 0.0, f2, f4);
    tessellator.draw();
    glDisable(32826);
    glPopMatrix();
    EntityPlayer* angler = entityfishhook->getAngler();
    if (angler != nullptr)
    {
        float f9 = ((angler->prevRotationYaw + (angler->rotationYaw - angler->prevRotationYaw) * f1) * 3.141593f) / 180.0f;
        double d3 = RevisionEngine::util::MathHelper::sin(f9);
        double d5 = RevisionEngine::util::MathHelper::cos(f9);
        float f11 = angler->getSwingProgress(f1);
        float f12 = RevisionEngine::util::MathHelper::sin(RevisionEngine::util::MathHelper::sqrt_float(f11) * 3.141593f);
        RevisionEngine::util::Vec3D* vec3d = RevisionEngine::util::Vec3D::createVector(-0.5, 0.029999999999999999, 0.80000000000000004);
        vec3d->rotateAroundX((-(angler->prevRotationPitch + (angler->rotationPitch - angler->prevRotationPitch) * f1) * 3.141593f) / 180.0f);
        vec3d->rotateAroundY((-(angler->prevRotationYaw + (angler->rotationYaw - angler->prevRotationYaw) * f1) * 3.141593f) / 180.0f);
        vec3d->rotateAroundY(f12 * 0.5f);
        vec3d->rotateAroundX(-f12 * 0.7f);
        double d7 = angler->prevPosX + (angler->posX - angler->prevPosX) * static_cast<double>(f1) + vec3d->xCoord;
        double d8 = angler->prevPosY + (angler->posY - angler->prevPosY) * static_cast<double>(f1) + vec3d->yCoord;
        double d9 = angler->prevPosZ + (angler->posZ - angler->prevPosZ) * static_cast<double>(f1) + vec3d->zCoord;
        if (renderManager->options->thirdPersonView > 0)
        {
            float f10 = ((angler->prevRenderYawOffset + (angler->renderYawOffset - angler->prevRenderYawOffset) * f1) * 3.141593f) / 180.0f;
            double d4 = RevisionEngine::util::MathHelper::sin(f10);
            double d6 = RevisionEngine::util::MathHelper::cos(f10);
            d7 = (angler->prevPosX + (angler->posX - angler->prevPosX) * static_cast<double>(f1)) - d6 * 0.34999999999999998 - d4 * 0.84999999999999998;
            d8 = (angler->prevPosY + (angler->posY - angler->prevPosY) * static_cast<double>(f1)) - 0.45000000000000001;
            d9 = ((angler->prevPosZ + (angler->posZ - angler->prevPosZ) * static_cast<double>(f1)) - d4 * 0.34999999999999998) + d6 * 0.84999999999999998;
        }
        double d10 = entityfishhook->prevPosX + (entityfishhook->posX - entityfishhook->prevPosX) * static_cast<double>(f1);
        double d11 = entityfishhook->prevPosY + (entityfishhook->posY - entityfishhook->prevPosY) * static_cast<double>(f1) + 0.25;
        double d12 = entityfishhook->prevPosZ + (entityfishhook->posZ - entityfishhook->prevPosZ) * static_cast<double>(f1);
        double d13 = static_cast<float>(d7 - d10);
        double d14 = static_cast<float>(d8 - d11);
        double d15 = static_cast<float>(d9 - d12);
        glDisable(3553);
        glDisable(2896);
        tessellator.startDrawing(3);
        tessellator.setColorOpaque_I(0);
        int j = 16;
        for (int k = 0; k <= j; k++)
        {
            float f13 = static_cast<float>(k) / static_cast<float>(j);
            tessellator.addVertex(d + d13 * static_cast<double>(f13), d1 + d14 * static_cast<double>(f13 * f13 + f13) * 0.5 + 0.25, d2 + d15 * static_cast<double>(f13));
        }
        tessellator.draw();
        glEnable(2896);
        glEnable(3553);
    }
}

} // namespace RevisionEngine