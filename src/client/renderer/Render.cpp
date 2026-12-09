#include "client/renderer/Render.h"

#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/entity/Entity.h"
#include "world/entity/animal/EntityAnimal.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "client/gui/FontRenderer.h"
#include "client/model/ModelBiped.h"
#include "client/renderer/RenderBlocks.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/EnvironmentMode.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

Render::Render() : renderManager(nullptr), renderBlocks(new RenderBlocks()), shadowSize(0.0f), shadowOpaque(1.0f)
{
    modelBase = new ModelBiped();
}

void Render::loadTexture(const std::string& s)
{
    RenderEngine* renderengine = renderManager->renderEngine;
    renderengine->bindTexture(renderengine->getTexture(s));
}

bool Render::loadDownloadableImageTexture(const std::string& s, const std::string* s1)
{
    // DEFERRED: Java calls renderengine.getTextureForDownloadableImage(s, s1)
    // - the downloadable-image texture path (RenderEngine) is not ported.
    // Java returns false whenever the image is not downloadable, which the
    // ported callers treat as "use the normal texture".
    (void)s;
    (void)s1;
    return false;
}

void Render::renderEntityOnFire(Entity* entity, double d, double d1, double d2, float f)
{
    if (util::EnvironmentMode::isPocket())
    {
        renderEntityOnFirePocket(entity, d, d1, d2);
        return;
    }
    (void)f;
    glDisable(2896);
    int i = Block::fire->blockIndexInTexture;
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    float f1 = static_cast<float>(j) / 256.0f;
    float f3 = (static_cast<float>(j) + 15.99f) / 256.0f;
    float f5 = static_cast<float>(k) / 256.0f;
    float f7 = (static_cast<float>(k) + 15.99f) / 256.0f;
    // Java declares f1/f3/f5/f7 here and recomputes the same values from
    // j/k inside the loop below, so they stay unused (kept for fidelity).
    (void)f1;
    (void)f3;
    (void)f5;
    (void)f7;
    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    float f9 = entity->width * 1.4f;
    glScalef(f9, f9, f9);
    loadTexture("/terrain.png");
    Tessellator& tessellator = Tessellator::instance;
    float f10 = 0.5f;
    float f11 = 0.0f;
    float f12 = entity->height / f9;
    float f13 = static_cast<float>(entity->posY - entity->boundingBox->minY);
    glRotatef(-renderManager->playerViewY, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, -0.3f + static_cast<float>(static_cast<int>(f12)) * 0.02f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    float f14 = 0.0f;
    int l = 0;
    tessellator.startDrawingQuads();
    while (f12 > 0.0f)
    {
        float f2;
        float f4;
        float f6;
        float f8;
        if (l % 2 == 0)
        {
            f2 = static_cast<float>(j) / 256.0f;
            f4 = (static_cast<float>(j) + 15.99f) / 256.0f;
            f6 = static_cast<float>(k) / 256.0f;
            f8 = (static_cast<float>(k) + 15.99f) / 256.0f;
        }
        else
        {
            f2 = static_cast<float>(j) / 256.0f;
            f4 = (static_cast<float>(j) + 15.99f) / 256.0f;
            f6 = static_cast<float>(k + 16) / 256.0f;
            f8 = (static_cast<float>(k + 16) + 15.99f) / 256.0f;
        }
        if ((l / 2) % 2 == 0)
        {
            float f15 = f4;
            f4 = f2;
            f2 = f15;
        }
        tessellator.addVertexWithUV(f10 - f11, 0.0f - f13, f14, f4, f8);
        tessellator.addVertexWithUV(-f10 - f11, 0.0f - f13, f14, f2, f8);
        tessellator.addVertexWithUV(-f10 - f11, 1.4f - f13, f14, f2, f6);
        tessellator.addVertexWithUV(f10 - f11, 1.4f - f13, f14, f4, f6);
        f12 -= 0.45f;
        f13 -= 0.45f;
        // Pocket's flame overlay keeps every layer at the bottom layer's
        // width instead of tapering the middle and top layers.
        if (!util::EnvironmentMode::isPocket())
        {
            f10 *= 0.9f;
        }
        f14 += 0.03f;
        l++;
    }
    tessellator.draw();
    glPopMatrix();
    glEnable(2896);
}

void Render::renderEntityOnFirePocket(Entity* entity, double d, double d1, double d2)
{
    glDisable(2896);
    const int texture = Block::fire->blockIndexInTexture;
    const int textureX = (texture & 0xf) << 4;
    const int textureY = texture & 0xf0;
    const float u0 = static_cast<float>(textureX) / 256.0f;
    const float u1 = (static_cast<float>(textureX) + 15.99f) / 256.0f;
    const float v0 = static_cast<float>(textureY) / 256.0f;
    const float v1 = (static_cast<float>(textureY) + 15.99f) / 256.0f;

    glPushMatrix();
    // Pocket's entity position is its eye/foot offset; the base renderer
    // subtracted that offset from the flame's model bounds instead.
    glTranslatef(static_cast<float>(d), static_cast<float>(d1) - entity->yOffset, static_cast<float>(d2));
    const float scale = entity->width * 1.4f;
    glScalef(scale, scale, scale);
    glRotatef(-renderManager->playerViewY, 0.0f, 1.0f, 0.0f);

    // Pocket derives the number of flame layers from height / width,
    // not from the scaled height used by the Java path.
    const float layerHeight = entity->height / entity->width;
    glTranslatef(0.0f, 0.0f, -0.4f + static_cast<float>(static_cast<int>(layerHeight)) * 0.02f);
    loadTexture("/terrain.png");
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.setNormal(0.0f, 1.0f, 0.0f);
    float right = 1.0f;
    const float halfWidth = 0.5f;
    float verticalOffset = 0.0f;
    float layer = 0.0f;
    while (layerHeight - layer > 0.0f)
    {
        const float depth = -0.04f * layer;
        tessellator.addVertexWithUV(right - halfWidth, 0.0f - verticalOffset, depth, u1, v1);
        tessellator.addVertexWithUV(-halfWidth, 0.0f - verticalOffset, depth, u0, v1);
        tessellator.addVertexWithUV(-halfWidth, 1.4f - verticalOffset, depth, u0, v0);
        tessellator.addVertexWithUV(right - halfWidth, 1.4f - verticalOffset, depth, u1, v0);
        verticalOffset -= 1.0f;
        right *= 0.9f;
        layer += 1.0f;
    }
    tessellator.draw();
    glPopMatrix();
    glEnable(2896);
}

void Render::renderShadow(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    // Shadows are unlit overlays. Leaving the entity pass's lighting enabled
    // would shade them through the stale colour material (GLES1 cannot track
    // per-vertex colours into GL_COLOR_MATERIAL), tinting every shadow.
    const bool lightingEnabled = glIsEnabled(2896) != 0;
    if (lightingEnabled)
    {
        glDisable(2896);
    }
    glEnable(3042);
    glBlendFunc(770, 771);
    RenderEngine* renderengine = renderManager->renderEngine;
    renderengine->bindTexture(renderengine->getTexture("%clamp%/misc/shadow.png"));
    World* world = getWorldFromRenderManager();
    glDepthMask(false);
    float f2 = shadowSize;
    if (dynamic_cast<EntityLiving*>(entity) != nullptr)
    {
        EntityLiving* entityliving = static_cast<EntityLiving*>(entity);
        f2 *= entityliving->func_35159_aC();
        if (dynamic_cast<EntityAnimal*>(entity) != nullptr)
        {
            EntityAnimal* entityanimal = static_cast<EntityAnimal*>(entity);
            if (entityanimal->isChild())
            {
                f2 *= 0.5f;
            }
        }
    }
    double d3 = entity->lastTickPosX + (entity->posX - entity->lastTickPosX) * static_cast<double>(f1);
    double d4 = entity->lastTickPosY + (entity->posY - entity->lastTickPosY) * static_cast<double>(f1) + static_cast<double>(entity->getShadowSize());
    double d5 = entity->lastTickPosZ + (entity->posZ - entity->lastTickPosZ) * static_cast<double>(f1);
    // The local player's origin is at eye height (feet + 1.62) whereas every
    // other entity's origin is at its feet, so drop the shadow by 1.62 to put it back on the ground.
    float fYLocalPlayerShadowOffset = 0.0f;
    if (dynamic_cast<EntityPlayerSP*>(entity) != nullptr)
    {
        d4 -= 1.62;
        fYLocalPlayerShadowOffset = -1.62f;
    }
    int i = RevisionEngine::util::MathHelper::floor_double(d3 - static_cast<double>(f2));
    int j = RevisionEngine::util::MathHelper::floor_double(d3 + static_cast<double>(f2));
    int k = RevisionEngine::util::MathHelper::floor_double(d4 - static_cast<double>(f2));
    int l = RevisionEngine::util::MathHelper::floor_double(d4);
    int i1 = RevisionEngine::util::MathHelper::floor_double(d5 - static_cast<double>(f2));
    int j1 = RevisionEngine::util::MathHelper::floor_double(d5 + static_cast<double>(f2));
    double d6 = d - d3;
    double d7 = d1 - d4;
    double d8 = d2 - d5;
    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    for (int k1 = i; k1 <= j; k1++)
    {
        for (int l1 = k; l1 <= l; l1++)
        {
            for (int i2 = i1; i2 <= j1; i2++)
            {
                int j2 = world->getBlockId(k1, l1 - 1, i2);
                if (j2 > 0 && world->getBlockLightValue(k1, l1, i2) > 3)
                {
                    renderShadowOnBlock(Block::blocksList[static_cast<std::size_t>(j2)], d, d1 + static_cast<double>(entity->getShadowSize()) + static_cast<double>(fYLocalPlayerShadowOffset), d2, k1, l1, i2, f, f2, d6, d7 + static_cast<double>(entity->getShadowSize()) + static_cast<double>(fYLocalPlayerShadowOffset), d8);
                }
            }
        }
    }

    tessellator.draw();
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(3042);
    glDepthMask(true);
    if (lightingEnabled)
    {
        glEnable(2896);
    }
}

World* Render::getWorldFromRenderManager()
{
    return renderManager->worldObj;
}

void Render::renderShadowOnBlock(Block* block, double d, double d1, double d2, int i, int j, int k, float f, float f1, double d3, double d4, double d5)
{
    Tessellator& tessellator = Tessellator::instance;
    if (!block->renderAsNormalBlock())
    {
        return;
    }
    double d6 = (static_cast<double>(f) - (d1 - (static_cast<double>(j) + d4)) / 2.0) * 0.5 * static_cast<double>(getWorldFromRenderManager()->getLightBrightness(i, j, k));
    if (d6 < 0.0)
    {
        return;
    }
    if (d6 > 1.0)
    {
        d6 = 1.0;
    }
    tessellator.setColorRGBA_F(1.0f, 1.0f, 1.0f, static_cast<float>(d6));
    double d7 = static_cast<double>(i) + block->minX + d3;
    double d8 = static_cast<double>(i) + block->maxX + d3;
    double d9 = static_cast<double>(j) + block->minY + d4 + 0.015625;
    double d10 = static_cast<double>(k) + block->minZ + d5;
    double d11 = static_cast<double>(k) + block->maxZ + d5;
    float f2 = static_cast<float>((d - d7) / 2.0 / static_cast<double>(f1) + 0.5);
    float f3 = static_cast<float>((d - d8) / 2.0 / static_cast<double>(f1) + 0.5);
    float f4 = static_cast<float>((d2 - d10) / 2.0 / static_cast<double>(f1) + 0.5);
    float f5 = static_cast<float>((d2 - d11) / 2.0 / static_cast<double>(f1) + 0.5);
    tessellator.addVertexWithUV(d7, d9, d10, f2, f4);
    tessellator.addVertexWithUV(d7, d9, d11, f2, f5);
    tessellator.addVertexWithUV(d8, d9, d11, f3, f5);
    tessellator.addVertexWithUV(d8, d9, d10, f3, f4);
}

void Render::renderOffsetAABB(RevisionEngine::util::AxisAlignedBB* axisalignedbb, double d, double d1, double d2)
{
    glDisable(3553);
    Tessellator& tessellator = Tessellator::instance;
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    tessellator.startDrawingQuads();
    tessellator.setTranslationD(d, d1, d2);
    tessellator.setNormal(0.0f, 0.0f, -1.0f);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->maxY, axisalignedbb->minZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->maxY, axisalignedbb->minZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->minY, axisalignedbb->minZ);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->minY, axisalignedbb->minZ);
    tessellator.setNormal(0.0f, 0.0f, 1.0f);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->minY, axisalignedbb->maxZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->minY, axisalignedbb->maxZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->maxY, axisalignedbb->maxZ);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->maxY, axisalignedbb->maxZ);
    tessellator.setNormal(0.0f, -1.0f, 0.0f);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->minY, axisalignedbb->minZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->minY, axisalignedbb->minZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->minY, axisalignedbb->maxZ);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->minY, axisalignedbb->maxZ);
    tessellator.setNormal(0.0f, 1.0f, 0.0f);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->maxY, axisalignedbb->maxZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->maxY, axisalignedbb->maxZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->maxY, axisalignedbb->minZ);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->maxY, axisalignedbb->minZ);
    tessellator.setNormal(-1.0f, 0.0f, 0.0f);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->minY, axisalignedbb->maxZ);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->maxY, axisalignedbb->maxZ);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->maxY, axisalignedbb->minZ);
    tessellator.addVertex(axisalignedbb->minX, axisalignedbb->minY, axisalignedbb->minZ);
    tessellator.setNormal(1.0f, 0.0f, 0.0f);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->minY, axisalignedbb->minZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->maxY, axisalignedbb->minZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->maxY, axisalignedbb->maxZ);
    tessellator.addVertex(axisalignedbb->maxX, axisalignedbb->minY, axisalignedbb->maxZ);
    tessellator.setTranslationD(0.0, 0.0, 0.0);
    tessellator.draw();
    glEnable(3553);
}

void Render::renderAABB(const RevisionEngine::util::AxisAlignedBB& axisalignedbb)
{
    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.minY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.maxY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.minY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.maxY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.maxY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.minY, axisalignedbb.maxZ);
    tessellator.draw();
}

void Render::setRenderManager(RenderManager* rendermanager)
{
    renderManager = rendermanager;
}

void Render::doRenderShadowAndFire(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    (void)f;
    if (!renderManager->guiRender && renderManager->options->fancyGraphics && renderManager->options->entityShadows && shadowSize > 0.0f)
    {
        double d3 = renderManager->getDistanceToCamera(entity->posX, entity->posY, entity->posZ);
        float f2 = static_cast<float>((1.0 - d3 / 256.0) * static_cast<double>(shadowOpaque));
        if (f2 > 0.0f)
        {
            renderShadow(entity, d, d1, d2, f2, f1);
        }
    }
    if (entity->isBurning())
    {
        renderEntityOnFire(entity, d, d1, d2, f1);
    }
}

FontRenderer* Render::getFontRendererFromRenderManager()
{
    return renderManager->getFontRenderer();
}

} // namespace RevisionEngine

