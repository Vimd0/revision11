#include "client/renderer/ItemRenderer.h"

#include <chrono>
#include <cmath>
#include <cstdint>

#include "platform/GL.h"
#include "client/Minecraft.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/level/block/BlockGrass.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "world/item/EnumAction.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemBlock.h"
#include "world/item/ItemMap.h"
#include "world/item/ItemStack.h"
#include "client/map/MapData.h"
#include "client/map/MapItemRenderer.h"
#include "world/level/material/Material.h"
#include "client/renderer/OpenGlHelper.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/renderer/entity/RenderPlayer.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/EnvironmentMode.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

namespace
{

std::int64_t currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

} // namespace

void ItemRenderer::renderItemIn2D(Tessellator& tessellator, float u0, float v0, float u1, float v1, int sheetWidth, int sheetHeight, float thickness, bool smoothUv)
{
    const int kSegments = 16;
    const float kStep = 1.0f / static_cast<float>(kSegments);
    const float kCentre = 0.5f * kStep;
    const float uRange = u1 - u0;
    const float vRange = v0 - v1;

    tessellator.startDrawingQuads();
    for (int yp = 0; yp < kSegments; yp++)
    {
        const float y0 = static_cast<float>(yp) * kStep;
        const float y1 = y0 + kStep;
        const float vRow0 = v1 + vRange * (static_cast<float>(yp) * kStep);
        const float vRow1 = vRow0 + vRange * kStep;
        const float vCentre = v1 + vRange * (static_cast<float>(yp) * kStep + kCentre);
        for (int xp = 0; xp < kSegments; xp++)
        {
            const float x0 = static_cast<float>(xp) * kStep;
            const float x1 = x0 + kStep;
            const float uLeft = u0 + uRange * (static_cast<float>(xp) * kStep);
            const float uRight = uLeft + uRange * kStep;
            const float uCentre = u0 + uRange * (static_cast<float>(xp) * kStep + kCentre);

            // One texel per cell, so the sprite's alpha edge lands on a pixel
            // boundary and the face never reaches into the rest of the atlas.
            const float fu0 = smoothUv ? uLeft : uCentre;
            const float fu1 = smoothUv ? uRight : uCentre;
            const float fv0 = smoothUv ? vRow0 : vCentre;
            const float fv1 = smoothUv ? vRow1 : vCentre;

            tessellator.setNormal(0.0f, 0.0f, 1.0f);
            tessellator.addVertexWithUV(x0, y0, 0.0, fu0, fv0);
            tessellator.addVertexWithUV(x1, y0, 0.0, fu1, fv0);
            tessellator.addVertexWithUV(x1, y1, 0.0, fu1, fv1);
            tessellator.addVertexWithUV(x0, y1, 0.0, fu0, fv1);

            tessellator.setNormal(0.0f, 0.0f, -1.0f);
            tessellator.addVertexWithUV(x0, y1, -thickness, fu0, fv1);
            tessellator.addVertexWithUV(x1, y1, -thickness, fu1, fv1);
            tessellator.addVertexWithUV(x1, y0, -thickness, fu1, fv0);
            tessellator.addVertexWithUV(x0, y0, -thickness, fu0, fv0);

            // Every wall carries the colour of the cell it belongs to, so the
            // extruded side always matches the pixel it is attached to.
            const float wu0 = smoothUv ? uLeft : uCentre;
            const float wu1 = smoothUv ? uRight : uCentre;
            const float wv0 = smoothUv ? vRow0 : vCentre;
            const float wv1 = smoothUv ? vRow1 : vCentre;

            tessellator.setNormal(-1.0f, 0.0f, 0.0f);
            tessellator.addVertexWithUV(x0, y0, -thickness, wu0, wv0);
            tessellator.addVertexWithUV(x0, y0, 0.0, wu0, wv0);
            tessellator.addVertexWithUV(x0, y1, 0.0, wu0, wv1);
            tessellator.addVertexWithUV(x0, y1, -thickness, wu0, wv1);

            tessellator.setNormal(1.0f, 0.0f, 0.0f);
            tessellator.addVertexWithUV(x1, y1, -thickness, wu1, wv1);
            tessellator.addVertexWithUV(x1, y1, 0.0, wu1, wv1);
            tessellator.addVertexWithUV(x1, y0, 0.0, wu1, wv0);
            tessellator.addVertexWithUV(x1, y0, -thickness, wu1, wv0);

            tessellator.setNormal(0.0f, 1.0f, 0.0f);
            tessellator.addVertexWithUV(x0, y1, 0.0, wu0, wv1);
            tessellator.addVertexWithUV(x1, y1, 0.0, wu1, wv1);
            tessellator.addVertexWithUV(x1, y1, -thickness, wu1, wv1);
            tessellator.addVertexWithUV(x0, y1, -thickness, wu0, wv1);

            tessellator.setNormal(0.0f, -1.0f, 0.0f);
            tessellator.addVertexWithUV(x1, y0, 0.0, wu1, wv0);
            tessellator.addVertexWithUV(x0, y0, 0.0, wu0, wv0);
            tessellator.addVertexWithUV(x0, y0, -thickness, wu0, wv0);
            tessellator.addVertexWithUV(x1, y0, -thickness, wu1, wv0);
        }
    }
    tessellator.draw();
    (void)sheetWidth;
    (void)sheetHeight;
}

void ItemRenderer::renderGlintBox(RenderEngine* renderengine, RenderBlocks* renderblocks, Block* block, int damage)
{
    if (renderengine == nullptr || renderblocks == nullptr || block == nullptr)
    {
        return;
    }

    int k = block->getRenderType();
    if (k != 0 && k != 10 && k != 11 && k != 13 && k != 16 && k != 26 && k != 27 && k != 31 && k != 39)
    {
        return;
    }

    glDepthFunc(514);
    glDisable(2896);
    glEnable(3042);
    const float glintScale = 0.125f;
    const float f = 0.76f;
    float cr = 0.5f * f;
    float cg = 0.25f * f;
    float cb = 0.8f * f;
    const bool emulatedGlint = renderengine->bindEnchantmentGlint(cr, cg, cb);
    glBlendFunc(emulatedGlint ? 1 : 768, 1);
    glColor4f(cr, cg, cb, 1.0f);
    glMatrixMode(5890);

    for (int pass = 0; pass < 2; pass++)
    {
        glPushMatrix();
        glScalef(glintScale, glintScale, glintScale);

        if (pass == 0)
        {
            float f1 = (static_cast<float>(currentTimeMillis() % 3000LL) / 3000.0f) / glintScale;
            glTranslatef(f1, 0.0f, 0.0f);
            glRotatef(-50.0f, 0.0f, 0.0f, 1.0f);
        }
        else
        {
            float f1 = (static_cast<float>(currentTimeMillis() % 4873LL) / 4873.0f) / glintScale;
            glTranslatef(-f1, 0.0f, 0.0f);
            glRotatef(10.0f, 0.0f, 0.0f, 1.0f);
        }

        renderblocks->glintOverride = true;
        renderblocks->renderBlockAsItem(block, damage, 1.0f);
        renderblocks->glintOverride = false;
        glPopMatrix();
    }

    glMatrixMode(5888);
    RenderHelper::restoreHudAlphaBlend();
    glEnable(2896);
    glDepthFunc(515);
}

ItemRenderer::ItemRenderer(client::Minecraft* minecraft)
{
    itemToRender = nullptr;
    equippedProgress = 0.0f;
    prevEquippedProgress = 0.0f;
    field_20099_f = -1;
    mc = minecraft;
    mapItemRenderer = new MapItemRenderer(minecraft->fontRenderer, minecraft->gameSettings, minecraft->renderEngine);
}

ItemRenderer::~ItemRenderer()
{
    delete itemToRender;
    itemToRender = nullptr;
}

bool ItemRenderer::sameRenderStack(ItemStack* first, ItemStack* second)
{
    if (first == nullptr || second == nullptr)
    {
        return first == second;
    }
    return first->itemID == second->itemID &&
        first->stackSize == second->stackSize &&
        first->getItemDamage() == second->getItemDamage() &&
        ItemStack::func_46154_a(first, second);
}

void ItemRenderer::setItemToRender(ItemStack* stack)
{
    if (stack == nullptr)
    {
        delete itemToRender;
        itemToRender = nullptr;
        return;
    }
    // Contents identical to the snapshot: keep it, so holding an item does not
    // allocate a copy every frame.
    if (sameRenderStack(stack, itemToRender))
    {
        return;
    }
    ItemStack* copy = stack->copy();
    delete itemToRender;
    itemToRender = copy;
}

void ItemRenderer::renderItem(EntityLiving* entityliving, ItemStack* itemstack, int i)
{
    glPushMatrix();
    if (itemstack->itemID < 256 && Block::blocksList[itemstack->itemID] != nullptr && RenderBlocks::renderItemIn3d(Block::blocksList[itemstack->itemID]->getRenderType()))
    {
        Block* block = Block::blocksList[itemstack->itemID];
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/terrain.png"));
        renderBlocksInstance.pocketHeldGrass = util::EnvironmentMode::isPocket() && block->blockID == Block::grass->blockID;
        renderBlocksInstance.renderBlockAsItem(block, itemstack->getItemDamage(), 1.0f);
        renderBlocksInstance.pocketHeldGrass = false;

        if (itemstack->func_40713_r())
        {
            renderGlintBox(mc->renderEngine, &renderBlocksInstance, block, itemstack->getItemDamage());
        }
    }
    else
    {
        if (itemstack->itemID < 256)
        {
            mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/terrain.png"));
        }
        else
        {
            mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/items.png"));
        }
        Tessellator& tessellator = Tessellator::instance;
        int j = entityliving->getItemIcon(itemstack, i);
        float f = (static_cast<float>((j % 16) * 16) + 0.0f) / 256.0f;
        float f1 = (static_cast<float>((j % 16) * 16) + 15.99f) / 256.0f;
        float f2 = (static_cast<float>((j / 16) * 16) + 0.0f) / 256.0f;
        float f3 = (static_cast<float>((j / 16) * 16) + 15.99f) / 256.0f;
        float f4 = 0.0f;
        float f5 = 0.3f;
        glEnable(32826);
        glTranslatef(-f4, -f5, 0.0f);
        float f6 = 1.5f;
        glScalef(f6, f6, f6);
        glRotatef(50.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(335.0f, 0.0f, 0.0f, 1.0f);
        glTranslatef(-0.9375f, -0.0625f, 0.0f);
        renderItemIn2D(tessellator, f1, f2, f, f3, 256, 256, 0.0625f);
        if (itemstack != nullptr && itemstack->func_40713_r() && i == 0)
        {
            glDepthFunc(514);
            glDisable(2896);
            glEnable(3042);
            const float glintScale = 0.125f;
            const float f7 = 0.76f;
            float cr = 0.5f * f7;
            float cg = 0.25f * f7;
            float cb = 0.8f * f7;
            const bool emulatedGlint = mc->renderEngine->bindEnchantmentGlint(cr, cg, cb);
            glBlendFunc(emulatedGlint ? 1 : 768, 1);
            glColor4f(cr, cg, cb, 1.0f);
            glMatrixMode(5890);
            glPushMatrix();
            float f8 = glintScale;
            glScalef(f8, f8, f8);
            float f9 = (static_cast<float>(currentTimeMillis() % 3000LL) / 3000.0f) / f8;
            glTranslatef(f9, 0.0f, 0.0f);
            glRotatef(-50.0f, 0.0f, 0.0f, 1.0f);
            renderItemIn2D(tessellator, 0.0f, 0.0f, 1.0f, 1.0f, 256, 256, 0.0625f, true);
            glPopMatrix();
            glPushMatrix();
            glScalef(f8, f8, f8);
            f9 = (static_cast<float>(currentTimeMillis() % 4873LL) / 4873.0f) / f8;
            glTranslatef(-f9, 0.0f, 0.0f);
            glRotatef(10.0f, 0.0f, 0.0f, 1.0f);
            renderItemIn2D(tessellator, 0.0f, 0.0f, 1.0f, 1.0f, 256, 256, 0.0625f, true);
            glPopMatrix();
            glMatrixMode(5888);
            RenderHelper::restoreHudAlphaBlend();
            glEnable(2896);
            glDepthFunc(515);
        }
        glDisable(32826);
    }
    glPopMatrix();
}

void ItemRenderer::renderItemInFirstPerson(float f)
{
    float f1 = prevEquippedProgress + (equippedProgress - prevEquippedProgress) * f;
    EntityPlayer* entityplayer = mc->thePlayer;
    float f2 = entityplayer->prevRotationPitch + (entityplayer->rotationPitch - entityplayer->prevRotationPitch) * f;
    glPushMatrix();
    glRotatef(f2, 1.0f, 0.0f, 0.0f);
    glRotatef(entityplayer->prevRotationYaw + (entityplayer->rotationYaw - entityplayer->prevRotationYaw) * f, 0.0f, 1.0f, 0.0f);
    RenderHelper::enableStandardItemLighting(mc->gameSettings->entityShading);
    glPopMatrix();
    EntityPlayerSP* entityplayersp = dynamic_cast<EntityPlayerSP*>(entityplayer);
    if (entityplayersp != nullptr && mc->gameSettings->dynamicHand)
    {
        float f3 = entityplayersp->prevRenderArmPitch + (entityplayersp->renderArmPitch - entityplayersp->prevRenderArmPitch) * f;
        float f5 = entityplayersp->prevRenderArmYaw + (entityplayersp->renderArmYaw - entityplayersp->prevRenderArmYaw) * f;
        glRotatef((entityplayer->rotationPitch - f3) * 0.1f, 1.0f, 0.0f, 0.0f);
        glRotatef((entityplayer->rotationYaw - f5) * 0.1f, 0.0f, 1.0f, 0.0f);
    }
    ItemStack* itemstack = itemToRender;
    float f4 = mc->theWorld->getLightBrightness(RevisionEngine::util::MathHelper::floor_double(entityplayer->posX), RevisionEngine::util::MathHelper::floor_double(entityplayer->posY), RevisionEngine::util::MathHelper::floor_double(entityplayer->posZ));
    f4 = 1.0f;
    int i = mc->theWorld->getLightBrightnessForSkyBlocks(RevisionEngine::util::MathHelper::floor_double(entityplayer->posX), RevisionEngine::util::MathHelper::floor_double(entityplayer->posY), RevisionEngine::util::MathHelper::floor_double(entityplayer->posZ), 0);
    int k = i % 0x10000;
    int l = i / 0x10000;
    OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, static_cast<float>(k) / 1.0f, static_cast<float>(l) / 1.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    if (itemstack != nullptr)
    {
        int j = Item::itemsList[itemstack->itemID]->getColorFromDamage(itemstack->getItemDamage(), 0);
        float f9 = static_cast<float>(j >> 16 & 0xff) / 255.0f;
        float f14 = static_cast<float>(j >> 8 & 0xff) / 255.0f;
        float f20 = static_cast<float>(j & 0xff) / 255.0f;
        glColor4f(f4 * f9, f4 * f14, f4 * f20, 1.0f);
    }
    else
    {
        glColor4f(f4, f4, f4, 1.0f);
    }
    if (itemstack != nullptr && itemstack->itemID == Item::map->shiftedIndex)
    {
        glPushMatrix();
        float f6 = 0.8f;
        float f10 = entityplayer->getSwingProgress(f);
        float f15 = RevisionEngine::util::MathHelper::sin(f10 * 3.141593f);
        float f21 = RevisionEngine::util::MathHelper::sin(RevisionEngine::util::MathHelper::sqrt_float(f10) * 3.141593f);
        glTranslatef(-f21 * 0.4f, RevisionEngine::util::MathHelper::sin(RevisionEngine::util::MathHelper::sqrt_float(f10) * 3.141593f * 2.0f) * 0.2f, -f15 * 0.2f);
        f10 = (1.0f - f2 / 45.0f) + 0.1f;
        if (f10 < 0.0f)
        {
            f10 = 0.0f;
        }
        if (f10 > 1.0f)
        {
            f10 = 1.0f;
        }
        f10 = -RevisionEngine::util::MathHelper::cos(f10 * 3.141593f) * 0.5f + 0.5f;
        glTranslatef(0.0f, (0.0f * f6 - (1.0f - f1) * 1.2f - f10 * 0.5f) + 0.04f, -0.9f * f6);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(f10 * -85.0f, 0.0f, 0.0f, 1.0f);
        glEnable(32826);
        // Java binds RenderEngine::getTextureForDownloadableImage(skinUrl,
        // getEntityTexture()) here; the downloadable-image path is not ported,
        // so the default mob texture is always used.
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture(mc->thePlayer->getEntityTexture()));
        for (f15 = 0; f15 < 2; f15++)
        {
            f21 = f15 * 2 - 1;
            glPushMatrix();
            glTranslatef(-0.0f, -0.6f, 1.1f * (float)f21);
            glRotatef(-45 * f21, 1.0f, 0.0f, 0.0f);
            glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
            glRotatef(59.0f, 0.0f, 0.0f, 1.0f);
            glRotatef(-65 * f21, 0.0f, 1.0f, 0.0f);
            RenderPlayer* renderplayer = static_cast<RenderPlayer*>(RenderManager::getInstance()->getEntityRenderObject(mc->thePlayer));
            float f35 = 1.0f;
            glScalef(f35, f35, f35);
            if (renderplayer != nullptr)
            {
                renderplayer->drawFirstPersonHand();
            }
            glPopMatrix();
        }
        f15 = entityplayer->getSwingProgress(f);
        f21 = RevisionEngine::util::MathHelper::sin(f15 * f15 * 3.141593f);
        float f28 = RevisionEngine::util::MathHelper::sin(RevisionEngine::util::MathHelper::sqrt_float(f15) * 3.141593f);
        glRotatef(-f21 * 20.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(-f28 * 20.0f, 0.0f, 0.0f, 1.0f);
        glRotatef(-f28 * 80.0f, 1.0f, 0.0f, 0.0f);
        f15 = 0.38f;
        glScalef(f15, f15, f15);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
        glTranslatef(-1.0f, -1.0f, 0.0f);
        f21 = 0.015625f;
        glScalef(f21, f21, f21);
        MapData* mapdata = Item::map->getMapData(itemstack, mc->theWorld);
        mapItemRenderer->renderMap(mc->thePlayer, mc->renderEngine, mapdata, mc->theWorld);
        glPopMatrix();
    }
    else if (itemstack != nullptr)
    {
        glPushMatrix();
        float f7 = 0.8f;
        if (entityplayer->func_35205_Y() > 0 && !mc->theWorld->isBetaWorldFeature())
        {
            EnumAction enumaction = itemstack->getItemUseAction();
            if (enumaction == EnumAction::eat || enumaction == EnumAction::drink)
            {
                float f16 = (static_cast<float>(entityplayer->func_35205_Y()) - f) + 1.0f;
                float f22 = 1.0f - f16 / static_cast<float>(itemstack->getMaxItemUseDuration());
                float f29 = f22;
                float f32 = 1.0f - f29;
                f32 = f32 * f32 * f32;
                f32 = f32 * f32 * f32;
                f32 = f32 * f32 * f32;
                float f36 = 1.0f - f32;
                glTranslatef(0.0f, RevisionEngine::util::MathHelper::abs(RevisionEngine::util::MathHelper::cos((f16 / 4.0f) * 3.141593f) * 0.1f) * (static_cast<float>(static_cast<double>(f29) <= 0.20000000000000001 ? 0 : 1)), 0.0f);
                glTranslatef(f36 * 0.6f, -f36 * 0.5f, 0.0f);
                glRotatef(f36 * 90.0f, 0.0f, 1.0f, 0.0f);
                glRotatef(f36 * 10.0f, 1.0f, 0.0f, 0.0f);
                glRotatef(f36 * 30.0f, 0.0f, 0.0f, 1.0f);
            }
        }
        else
        {
            float f11 = entityplayer->getSwingProgress(f);
            float f17 = RevisionEngine::util::MathHelper::sin(f11 * 3.141593f);
            float f23 = RevisionEngine::util::MathHelper::sin(RevisionEngine::util::MathHelper::sqrt_float(f11) * 3.141593f);
            glTranslatef(-f23 * 0.4f, RevisionEngine::util::MathHelper::sin(RevisionEngine::util::MathHelper::sqrt_float(f11) * 3.141593f * 2.0f) * 0.2f, -f17 * 0.2f);
        }
        glTranslatef(0.7f * f7, -0.65f * f7 - (1.0f - f1) * 0.6f, -0.9f * f7);
        glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        glEnable(32826);
        float f12 = entityplayer->getSwingProgress(f);
        float f18 = RevisionEngine::util::MathHelper::sin(f12 * f12 * 3.141593f);
        float f24 = RevisionEngine::util::MathHelper::sin(RevisionEngine::util::MathHelper::sqrt_float(f12) * 3.141593f);
        glRotatef(-f18 * 20.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(-f24 * 20.0f, 0.0f, 0.0f, 1.0f);
        glRotatef(-f24 * 80.0f, 1.0f, 0.0f, 0.0f);
        f12 = 0.4f;
        glScalef(f12, f12, f12);
        if (entityplayer->func_35205_Y() > 0)
        {
            EnumAction enumaction1 = itemstack->getItemUseAction();
            if (enumaction1 == EnumAction::block)
            {
                glTranslatef(-0.5f, 0.2f, 0.0f);
                glRotatef(30.0f, 0.0f, 1.0f, 0.0f);
                glRotatef(-80.0f, 1.0f, 0.0f, 0.0f);
                glRotatef(60.0f, 0.0f, 1.0f, 0.0f);
            }
            else if (enumaction1 == EnumAction::bow && !mc->theWorld->isBetaWorldFeature())
            {
                glRotatef(-18.0f, 0.0f, 0.0f, 1.0f);
                glRotatef(-12.0f, 0.0f, 1.0f, 0.0f);
                glRotatef(-8.0f, 1.0f, 0.0f, 0.0f);
                glTranslatef(-0.9f, 0.2f, 0.0f);
                float f25 = static_cast<float>(itemstack->getMaxItemUseDuration()) - ((static_cast<float>(entityplayer->func_35205_Y()) - f) + 1.0f);
                float f30 = f25 / 20.0f;
                f30 = (f30 * f30 + f30 * 2.0f) / 3.0f;
                if (f30 > 1.0f)
                {
                    f30 = 1.0f;
                }
                if (f30 > 0.1f)
                {
                    glTranslatef(0.0f, RevisionEngine::util::MathHelper::sin((f25 - 0.1f) * 1.3f) * 0.01f * (f30 - 0.1f), 0.0f);
                }
                glTranslatef(0.0f, 0.0f, f30 * 0.1f);
                glRotatef(-335.0f, 0.0f, 0.0f, 1.0f);
                glRotatef(-50.0f, 0.0f, 1.0f, 0.0f);
                glTranslatef(0.0f, 0.5f, 0.0f);
                float f33 = 1.0f + f30 * 0.2f;
                glScalef(1.0f, 1.0f, f33);
                glTranslatef(0.0f, -0.5f, 0.0f);
                glRotatef(50.0f, 0.0f, 1.0f, 0.0f);
                glRotatef(335.0f, 0.0f, 0.0f, 1.0f);
            }
        }
        if (itemstack->getItem()->shouldRotateAroundWhenRendering())
        {
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        }
        if (itemstack->getItem()->func_46058_c())
        {
            renderItem(mc->thePlayer, itemstack, 0);
            int i1 = Item::itemsList[itemstack->itemID]->getColorFromDamage(itemstack->getItemDamage(), 1);
            float f26 = static_cast<float>(i1 >> 16 & 0xff) / 255.0f;
            float f31 = static_cast<float>(i1 >> 8 & 0xff) / 255.0f;
            float f34 = static_cast<float>(i1 & 0xff) / 255.0f;
            glColor4f(f4 * f26, f4 * f31, f4 * f34, 1.0f);
            renderItem(mc->thePlayer, itemstack, 1);
        }
        else
        {
            renderItem(mc->thePlayer, itemstack, 0);
        }
        glPopMatrix();
    }
    else
    {
        glPushMatrix();
        float f8 = 0.8f;
        float f13 = entityplayer->getSwingProgress(f);
        float f19 = RevisionEngine::util::MathHelper::sin(f13 * 3.141593f);
        float f27 = RevisionEngine::util::MathHelper::sin(RevisionEngine::util::MathHelper::sqrt_float(f13) * 3.141593f);
        glTranslatef(-f27 * 0.3f, RevisionEngine::util::MathHelper::sin(RevisionEngine::util::MathHelper::sqrt_float(f13) * 3.141593f * 2.0f) * 0.4f, -f19 * 0.4f);
        glTranslatef(0.8f * f8, -0.75f * f8 - (1.0f - f1) * 0.6f, -0.9f * f8);
        glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        glEnable(32826);
        f13 = entityplayer->getSwingProgress(f);
        f19 = RevisionEngine::util::MathHelper::sin(f13 * f13 * 3.141593f);
        f27 = RevisionEngine::util::MathHelper::sin(RevisionEngine::util::MathHelper::sqrt_float(f13) * 3.141593f);
        glRotatef(f27 * 70.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(-f19 * 20.0f, 0.0f, 0.0f, 1.0f);
        // Java binds RenderEngine::getTextureForDownloadableImage(skinUrl,
        // getEntityTexture()) here; the downloadable-image path is not ported,
        // so the default mob texture is always used.
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture(mc->thePlayer->getEntityTexture()));
        glTranslatef(-1.0f, 3.6f, 3.5f);
        glRotatef(120.0f, 0.0f, 0.0f, 1.0f);
        glRotatef(200.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(-135.0f, 0.0f, 1.0f, 0.0f);
        glScalef(1.0f, 1.0f, 1.0f);
        glTranslatef(5.6f, 0.0f, 0.0f);
        RenderPlayer* renderplayer = static_cast<RenderPlayer*>(RenderManager::getInstance()->getEntityRenderObject(mc->thePlayer));
        f27 = 1.0f;
        glScalef(f27, f27, f27);
        if (renderplayer != nullptr)
        {
            renderplayer->drawFirstPersonHand();
        }
        glPopMatrix();
    }
    glDisable(32826);
    RenderHelper::disableStandardItemLighting();
}

void ItemRenderer::renderOverlays(float f)
{
    glDisable(3008);
    if (mc->thePlayer->isBurning())
    {
        int i = mc->renderEngine->getTexture("/terrain.png");
        mc->renderEngine->bindTexture(i);
        renderFireInFirstPerson(f);
    }
    if (mc->thePlayer->isEntityInsideOpaqueBlock())
    {
        int j = RevisionEngine::util::MathHelper::floor_double(mc->thePlayer->posX);
        int l = RevisionEngine::util::MathHelper::floor_double(mc->thePlayer->posY);
        int i1 = RevisionEngine::util::MathHelper::floor_double(mc->thePlayer->posZ);
        int j1 = mc->renderEngine->getTexture("/terrain.png");
        mc->renderEngine->bindTexture(j1);
        int k1 = mc->theWorld->getBlockId(j, l, i1);
        if (mc->theWorld->isBlockNormalCube(j, l, i1))
        {
            renderInsideOfBlock(f, Block::blocksList[k1]->getBlockTextureFromSide(2));
        }
        else
        {
            for (int l1 = 0; l1 < 8; l1++)
            {
                float f1 = (static_cast<float>((l1 >> 0) % 2) - 0.5f) * mc->thePlayer->width * 0.9f;
                float f2 = (static_cast<float>((l1 >> 1) % 2) - 0.5f) * mc->thePlayer->height * 0.2f;
                float f3 = (static_cast<float>((l1 >> 2) % 2) - 0.5f) * mc->thePlayer->width * 0.9f;
                int i2 = RevisionEngine::util::MathHelper::floor_float(static_cast<float>(j) + f1);
                int j2 = RevisionEngine::util::MathHelper::floor_float(static_cast<float>(l) + f2);
                int k2 = RevisionEngine::util::MathHelper::floor_float(static_cast<float>(i1) + f3);
                if (mc->theWorld->isBlockNormalCube(i2, j2, k2))
                {
                    k1 = mc->theWorld->getBlockId(i2, j2, k2);
                }
            }
        }
        if (Block::blocksList[k1] != nullptr)
        {
            renderInsideOfBlock(f, Block::blocksList[k1]->getBlockTextureFromSide(2));
        }
    }
    if (mc->thePlayer->isInsideOfMaterial(Material::water) && !util::EnvironmentMode::isPocket())
    {
        int k = mc->renderEngine->getTexture("/misc/water.png");
        mc->renderEngine->bindTexture(k);
        renderWarpedTextureOverlay(f);
    }
    glEnable(3008);
}

void ItemRenderer::renderInsideOfBlock(float f, int i)
{
    (void)f;
    Tessellator& tessellator = Tessellator::instance;
    float f1 = mc->thePlayer->getEntityBrightness(f);
    f1 = 0.1f;
    glColor4f(f1, f1, f1, 0.5f);
    glPushMatrix();
    float f2 = -1.0f;
    float f3 = 1.0f;
    float f4 = -1.0f;
    float f5 = 1.0f;
    float f6 = -0.5f;
    float f7 = 0.0078125f;
    float f8 = static_cast<float>(i % 16) / 256.0f - f7;
    float f9 = (static_cast<float>(i % 16) + 15.99f) / 256.0f + f7;
    float f10 = static_cast<float>(i / 16) / 256.0f - f7;
    float f11 = (static_cast<float>(i / 16) + 15.99f) / 256.0f + f7;
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV(f2, f4, f6, f9, f11);
    tessellator.addVertexWithUV(f3, f4, f6, f8, f11);
    tessellator.addVertexWithUV(f3, f5, f6, f8, f10);
    tessellator.addVertexWithUV(f2, f5, f6, f9, f10);
    tessellator.draw();
    glPopMatrix();
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void ItemRenderer::renderWarpedTextureOverlay(float f)
{
    Tessellator& tessellator = Tessellator::instance;
    float f1 = mc->thePlayer->getEntityBrightness(f);
    glColor4f(f1, f1, f1, 0.5f);
    glEnable(3042);
    glBlendFunc(770, 771);
    glPushMatrix();
    float f2 = 4.0f;
    float f3 = -1.0f;
    float f4 = 1.0f;
    float f5 = -1.0f;
    float f6 = 1.0f;
    float f7 = -0.5f;
    float f8 = -mc->thePlayer->rotationYaw / 64.0f;
    float f9 = mc->thePlayer->rotationPitch / 64.0f;
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV(f3, f5, f7, f2 + f8, f2 + f9);
    tessellator.addVertexWithUV(f4, f5, f7, 0.0f + f8, f2 + f9);
    tessellator.addVertexWithUV(f4, f6, f7, 0.0f + f8, 0.0f + f9);
    tessellator.addVertexWithUV(f3, f6, f7, f2 + f8, 0.0f + f9);
    tessellator.draw();
    glPopMatrix();
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(3042);
}

void ItemRenderer::renderFireInFirstPerson(float f)
{
    (void)f;
    Tessellator& tessellator = Tessellator::instance;
    glColor4f(1.0f, 1.0f, 1.0f, 0.9f);
    glEnable(3042);
    glBlendFunc(770, 771);
    float f1 = 1.0f;
    for (int i = 0; i < 2; i++)
    {
        glPushMatrix();
        int j = Block::fire->blockIndexInTexture + i * 16;
        int k = (j & 0xf) << 4;
        int l = j & 0xf0;
        float f2 = static_cast<float>(k) / 256.0f;
        float f3 = (static_cast<float>(k) + 15.99f) / 256.0f;
        float f4 = static_cast<float>(l) / 256.0f;
        float f5 = (static_cast<float>(l) + 15.99f) / 256.0f;
        float f6 = (0.0f - f1) / 2.0f;
        float f7 = f6 + f1;
        float f8 = 0.0f - f1 / 2.0f;
        float f9 = f8 + f1;
        float f10 = -0.5f;
        glTranslatef(static_cast<float>(-(i * 2 - 1)) * 0.24f, -0.3f, 0.0f);
        glRotatef(static_cast<float>(i * 2 - 1) * 10.0f, 0.0f, 1.0f, 0.0f);
        tessellator.startDrawingQuads();
        tessellator.addVertexWithUV(f6, f8, f10, f3, f5);
        tessellator.addVertexWithUV(f7, f8, f10, f2, f5);
        tessellator.addVertexWithUV(f7, f9, f10, f2, f4);
        tessellator.addVertexWithUV(f6, f9, f10, f3, f4);
        tessellator.draw();
        glPopMatrix();
    }
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(3042);
}

void ItemRenderer::updateEquippedItem()
{
    prevEquippedProgress = equippedProgress;
    EntityPlayer* entityplayer = mc->thePlayer;
    ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
    if (!mc->gameSettings->itemSwapAnimation)
    {
        equippedProgress = 1.0f;
        prevEquippedProgress = 1.0f;
        setItemToRender(itemstack);
        field_20099_f = entityplayer->inventory->currentItem;
        return;
    }
    ItemStack* itemstack1 = itemstack;
    bool flag = field_20099_f == entityplayer->inventory->currentItem && itemstack1 != nullptr && itemToRender != nullptr && itemstack1->itemID == itemToRender->itemID;
    if (itemToRender == nullptr && itemstack1 == nullptr)
    {
        flag = true;
    }
    if (!flag && itemstack1 != nullptr && itemToRender != nullptr && sameRenderStack(itemstack1, itemToRender))
    {
        // Another slot holding an identical stack: adopt it without animating.
        flag = true;
    }
    if (flag && !sameRenderStack(itemstack1, itemToRender))
    {
        // Keep the snapshot current for rendering; this is not a switch.
        setItemToRender(itemstack1);
    }
    float f = 0.4f;
    float f1 = flag ? 1.0f : 0.0f;
    float f2 = f1 - equippedProgress;
    if (f2 < -f)
    {
        f2 = -f;
    }
    if (f2 > f)
    {
        f2 = f;
    }
    equippedProgress += f2;
    if (equippedProgress < 0.1f)
    {
        setItemToRender(itemstack1);
        field_20099_f = entityplayer->inventory->currentItem;
    }
}

void ItemRenderer::func_9449_b()
{
    equippedProgress = 0.0f;
}

void ItemRenderer::func_9450_c()
{
    equippedProgress = 0.0f;
}

} // namespace RevisionEngine

