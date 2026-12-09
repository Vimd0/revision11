#include "client/renderer/entity/RenderItem.h"

#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "client/Minecraft.h"
#include "world/entity/item/EntityItem.h"
#include "client/gui/FontRenderer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "client/renderer/ItemRenderer.h"
#include "client/renderer/Render.h"
#include "client/renderer/RenderBlocks.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/gui/ScaledResolution.h"
#include "client/renderer/Tessellator.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <algorithm>
#include <chrono>
#include <cmath>

namespace
{

std::int64_t currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

} // namespace

namespace RevisionEngine
{
static void snapGlintToPixels(float& x, float& y, float& w, float& h)
{
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr || mc->gameSettings == nullptr || mc->displayWidth <= 0 || mc->displayHeight <= 0)
    {
        return;
    }
    ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    const float sfx = static_cast<float>(mc->displayWidth) / static_cast<float>(scaledresolution.getScaledWidth());
    const float sfy = static_cast<float>(mc->displayHeight) / static_cast<float>(scaledresolution.getScaledHeight());
    if (sfx <= 0.0f || sfy <= 0.0f)
    {
        return;
    }
    float xx0 = std::ceil(x * sfx);
    float xx1 = std::floor((x + w) * sfx);
    float yy0 = std::ceil(y * sfy);
    float yy1 = std::floor((y + h) * sfy);
    xx0 += 0.5f;
    xx1 -= 0.5f;
    yy0 += 0.5f;
    yy1 -= 0.5f;
    const float nx = xx0 / sfx;
    const float ny = yy0 / sfy;
    w = (xx1 / sfx) - nx;
    h = (yy1 / sfy) - ny;
    x = nx;
    y = ny;
}

static int droppedStackCopyCount(int stackSize)
{
    if (stackSize < 2)
    {
        return 1;
    }
    if (stackSize < 16)
    {
        return 2;
    }
    if (stackSize < 32)
    {
        return 3;
    }
    return 4;
}

bool RenderItem::renderInFrame = false;

RenderItem::RenderItem()
{
    renderBlocks = new RenderBlocks();
    random = new RevisionEngine::util::Random();
    field_27004_a = true;
    zLevel = 0.0f;
    guiAlpha = 1.0f;
    shadowSize = 0.15f;
    shadowOpaque = 0.75f;
}

void RenderItem::doRenderItem(EntityItem* entityitem, double d, double d1, double d2, float f, float f1)
{
    (void)f;
    random->setSeed(187L);
    ItemStack* itemstack = entityitem->item;
    if (itemstack == nullptr || itemstack->getItem() == nullptr)
    {
        return;
    }
    glPushMatrix();
    float f2 = RevisionEngine::util::MathHelper::sin(((float)entityitem->age + f1) / 10.0f + entityitem->field_804_d) * 0.1f + 0.1f;
    float f3 = (((float)entityitem->age + f1) / 20.0f + entityitem->field_804_d) * 57.29578f;
    int byte0 = 1;
    if (entityitem->item->stackSize > 1)
    {
        byte0 = 2;
    }
    if (entityitem->item->stackSize > 5)
    {
        byte0 = 3;
    }
    if (entityitem->item->stackSize > 20)
    {
        byte0 = 4;
    }
    if (entityitem->item->stackSize > 40)
    {
        byte0 = 5;
    }
    glTranslatef((float)d, (float)d1 + f2, (float)d2);
    glEnable(32826);
    if (itemstack->itemID < 256 && Block::blocksList[static_cast<std::size_t>(itemstack->itemID)] != nullptr && RenderBlocks::renderItemIn3d(Block::blocksList[static_cast<std::size_t>(itemstack->itemID)]->getRenderType()))
    {
        glRotatef(f3, 0.0f, 1.0f, 0.0f);
        if (renderInFrame)
        {
            glScalef(1.25f, 1.25f, 1.25f);
            glTranslatef(0.0f, 0.05f, 0.0f);
            glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
        }
        loadTexture("/terrain.png");
        float f4 = 0.25f;
        int k = Block::blocksList[static_cast<std::size_t>(itemstack->itemID)]->getRenderType();
        if (k == 1 || k == 19 || k == 12 || k == 2)
        {
            f4 = 0.5f;
        }
        glScalef(f4, f4, f4);
        for (int j1 = 0; j1 < byte0; j1++)
        {
            glPushMatrix();
            if (j1 > 0)
            {
                float f7 = ((random->nextFloat() * 2.0f - 1.0f) * 0.2f) / f4;
                float f10 = ((random->nextFloat() * 2.0f - 1.0f) * 0.2f) / f4;
                float f13 = ((random->nextFloat() * 2.0f - 1.0f) * 0.2f) / f4;
                glTranslatef(f7, f10, f13);
            }
            float f8 = 1.0f;
            Block* block = Block::blocksList[static_cast<std::size_t>(itemstack->itemID)];
            renderBlocks->renderBlockAsItem(block, itemstack->getItemDamage(), f8);

            if (itemstack->func_40713_r())
            {
                ItemRenderer::renderGlintBox(renderManager->renderEngine, renderBlocks, block, itemstack->getItemDamage());
            }

            glPopMatrix();
        }
    }
    else if (itemstack->getItem()->func_46058_c())
    {
        if (renderInFrame)
        {
            glScalef(0.5128205f, 0.5128205f, 0.5128205f);
            glTranslatef(0.0f, -0.05f, 0.0f);
        }
        else
        {
            glScalef(0.5f, 0.5f, 0.5f);
        }
        loadTexture("/gui/items.png");
        for (int i = 0; i <= 1; i++)
        {
            random->setSeed(187L);
            int l = itemstack->getItem()->func_46057_a(itemstack->getItemDamage(), i);
            float f5 = 1.0f;
            if (field_27004_a)
            {
                int k1 = Item::itemsList[static_cast<std::size_t>(itemstack->itemID)]->getColorFromDamage(itemstack->getItemDamage(), i);
                float f11 = (float)(k1 >> 16 & 0xff) / 255.0f;
                float f14 = (float)(k1 >> 8 & 0xff) / 255.0f;
                float f16 = (float)(k1 & 0xff) / 255.0f;
                glColor4f(f11 * f5, f14 * f5, f16 * f5, 1.0f);
                renderDroppedItem(entityitem, l, byte0, f1, f11 * f5, f14 * f5, f16 * f5);
            }
            else
            {
                renderDroppedItem(entityitem, l, byte0, f1, 1.0f, 1.0f, 1.0f);
            }
        }
    }
    else
    {
        if (renderInFrame)
        {
            glScalef(0.5128205f, 0.5128205f, 0.5128205f);
            glTranslatef(0.0f, -0.05f, 0.0f);
        }
        else
        {
            glScalef(0.5f, 0.5f, 0.5f);
        }
        int j = itemstack->getIconIndex();
        if (itemstack->itemID < 256)
        {
            loadTexture("/terrain.png");
        }
        else
        {
            loadTexture("/gui/items.png");
        }
        if (field_27004_a)
        {
            int i1 = Item::itemsList[static_cast<std::size_t>(itemstack->itemID)]->getColorFromDamage(itemstack->getItemDamage(), 0);
            float f6 = (float)(i1 >> 16 & 0xff) / 255.0f;
            float f9 = (float)(i1 >> 8 & 0xff) / 255.0f;
            float f12 = (float)(i1 & 0xff) / 255.0f;
            float f15 = 1.0f;
            glColor4f(f6 * f15, f9 * f15, f12 * f15, 1.0f);
            renderDroppedItem(entityitem, j, byte0, f1, f6 * f15, f9 * f15, f12 * f15);
        }
        else
        {
            renderDroppedItem(entityitem, j, byte0, f1, 1.0f, 1.0f, 1.0f);
        }
    }
    glDisable(32826);
    glPopMatrix();
}

void RenderItem::renderDroppedItem(EntityItem* entityitem, int iconIndex, int copyCount, float partialTicks, float r, float g, float b)
{
    Tessellator& tessellator = Tessellator::instance;
    float f = static_cast<float>((iconIndex % 16) * 16 + 0) / 256.0f;
    float f1 = static_cast<float>((iconIndex % 16) * 16 + 16) / 256.0f;
    float f2 = static_cast<float>((iconIndex / 16) * 16 + 0) / 256.0f;
    float f3 = static_cast<float>((iconIndex / 16) * 16 + 16) / 256.0f;
    float f4 = 1.0f;
    float f5 = 0.5f;
    float f6 = 0.25f;
    float f7;

    if (renderManager->options->fancyGraphics && renderManager->options->items3D)
    {
        glPushMatrix();
        if (renderInFrame)
        {
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        }
        else
        {
            glRotatef((((float)entityitem->age + partialTicks) / 20.0f + entityitem->field_804_d) * 57.29578f, 0.0f, 1.0f, 0.0f);
        }
        float f8 = 0.0625f;
        f7 = 0.021875f;
        ItemStack* itemstack = entityitem->item;
        int j = itemstack->stackSize;
        int k = droppedStackCopyCount(j);

        glTranslatef(-f5, -f6, -((f8 + f7) * (float)k / 2.0f));
        for (int l = 0; l < k; l++)
        {
            glTranslatef(0.0f, 0.0f, f8 + f7);
            if (itemstack != nullptr && itemstack->itemID < 256 && Block::blocksList[static_cast<std::size_t>(itemstack->itemID)] != nullptr)
            {
                loadTexture("/terrain.png");
            }
            else
            {
                loadTexture("/gui/items.png");
            }
            glColor4f(r, g, b, 1.0f);
            ItemRenderer::renderItemIn2D(tessellator, f1, f2, f, f3, 256, 256, f8);

            if (itemstack != nullptr && itemstack->func_40713_r())
            {
                // glint overlay: two scrolling passes in texture space
                glDepthFunc(514); // Java GL_EQUAL: glint only over the item
                glDisable(2896);
                glEnable(3042);
                // Console and Java magnify the glint 8x and tint it by 0.76.
                // Scroll rate stays constant by dividing the offset by the scale.
                const float glintScale = 0.125f;
                float f9 = 0.76f;
                float cr = 0.5f * f9;
                float cg = 0.25f * f9;
                float cb = 0.8f * f9;
                const bool emulatedGlint = renderManager->renderEngine->bindEnchantmentGlint(cr, cg, cb);
                glBlendFunc(emulatedGlint ? 1 : 768, 1);
                glColor4f(cr, cg, cb, 1.0f);
                glMatrixMode(5890);
                glPushMatrix();
                float f10 = glintScale;
                glScalef(f10, f10, f10);
                float f11 = (float)(currentTimeMillis() % 3000LL) / 3000.0f / f10;
                glTranslatef(f11, 0.0f, 0.0f);
                glRotatef(-50.0f, 0.0f, 0.0f, 1.0f);
                ItemRenderer::renderItemIn2D(tessellator, 0.0f, 0.0f, 1.0f, 1.0f, 256, 256, f8, true);
                glPopMatrix();
                glPushMatrix();
                glScalef(f10, f10, f10);
                f11 = (float)(currentTimeMillis() % 4873LL) / 4873.0f / f10;
                glTranslatef(-f11, 0.0f, 0.0f);
                glRotatef(10.0f, 0.0f, 0.0f, 1.0f);
                ItemRenderer::renderItemIn2D(tessellator, 0.0f, 0.0f, 1.0f, 1.0f, 256, 256, f8, true);
                glPopMatrix();
                glMatrixMode(5888);
                glDisable(3042);
                glEnable(2896);
                glDepthFunc(515);
            }
        }
        glPopMatrix();
    }
    else
    {
        for (int i1 = 0; i1 < copyCount; i1++)
        {
            glPushMatrix();
            if (i1 > 0)
            {
                f7 = (random->nextFloat() * 2.0f - 1.0f) * 0.3f;
                float f12 = (random->nextFloat() * 2.0f - 1.0f) * 0.3f;
                float f13 = (random->nextFloat() * 2.0f - 1.0f) * 0.3f;
                glTranslatef(f7, f12, f13);
            }
            if (!renderInFrame)
            {
                glRotatef(180.0f - renderManager->playerViewY, 0.0f, 1.0f, 0.0f);
            }
            glColor4f(r, g, b, 1.0f);
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 1.0f, 0.0f);
            tessellator.addVertexWithUV(0.0f - f5, 0.0f - f6, 0.0, f, f3);
            tessellator.addVertexWithUV(f4 - f5, 0.0f - f6, 0.0, f1, f3);
            tessellator.addVertexWithUV(f4 - f5, 1.0f - f6, 0.0, f1, f2);
            tessellator.addVertexWithUV(0.0f - f5, 1.0f - f6, 0.0, f, f2);
            tessellator.draw();
            glPopMatrix();
        }
    }
}

void RenderItem::func_40267_a(int i, int j)
{
    Tessellator& tessellator = Tessellator::instance;
    float f = (float)((i % 16) * 16 + 0) / 256.0f;
    float f1 = (float)((i % 16) * 16 + 16) / 256.0f;
    float f2 = (float)((i / 16) * 16 + 0) / 256.0f;
    float f3 = (float)((i / 16) * 16 + 16) / 256.0f;
    float f4 = 1.0f;
    float f5 = 0.5f;
    float f6 = 0.25f;
    for (int k = 0; k < j; k++)
    {
        glPushMatrix();
        if (k > 0)
        {
            float f7 = (random->nextFloat() * 2.0f - 1.0f) * 0.3f;
            float f8 = (random->nextFloat() * 2.0f - 1.0f) * 0.3f;
            float f9 = (random->nextFloat() * 2.0f - 1.0f) * 0.3f;
            glTranslatef(f7, f8, f9);
        }
        glRotatef(180.0f - renderManager->playerViewY, 0.0f, 1.0f, 0.0f);
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, 1.0f, 0.0f);
        tessellator.addVertexWithUV(0.0f - f5, 0.0f - f6, 0.0, f, f3);
        tessellator.addVertexWithUV(f4 - f5, 0.0f - f6, 0.0, f1, f3);
        tessellator.addVertexWithUV(f4 - f5, 1.0f - f6, 0.0, f1, f2);
        tessellator.addVertexWithUV(0.0f - f5, 1.0f - f6, 0.0, f, f2);
        tessellator.draw();
        glPopMatrix();
    }
}

void RenderItem::drawItemIntoGui(FontRenderer* fontrenderer, RenderEngine* renderengine, int itemID, int damage, int iconIndex, int x, int y, bool hotbarIcon)
{
    (void)fontrenderer;
    (void)renderengine;

    if (itemID < 256 && Block::blocksList[static_cast<std::size_t>(itemID)] != nullptr && RenderBlocks::renderItemIn3d(Block::blocksList[static_cast<std::size_t>(itemID)]->getRenderType()))
    {
        // DrawItemIntoGui block path — isometric 3D preview in GUI slot.
        Block* block = Block::blocksList[static_cast<std::size_t>(itemID)];
        const util::GameSettings* settings = client::Minecraft::theMinecraft != nullptr ? client::Minecraft::theMinecraft->gameSettings : nullptr;
        const bool consoleUI = settings != nullptr && settings->uiTheme == 1;
        // Console renders the hotbar slot items on its 24-unit slot controls,
        // while inventory/container slots use the plain Java 16-unit icon.
        const bool consoleHotbar = consoleUI && hotbarIcon;
        renderengine->bindTexture(renderengine->getTexture("/terrain.png"));
        glPushMatrix();
        if (consoleHotbar)
        {
            // Console draws 3D GUI items on a 16-unit icon cell scaled by 0.55
            glTranslatef(static_cast<float>(x), static_cast<float>(y), -3.0f + zLevel);
            glScalef(16.0f, 16.0f, 1.0f);
            glTranslatef(0.5f, 0.5f, 0.0f);
            glScalef(0.55f, 0.55f, -1.0f);
            glRotatef(210.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        }
        else
        {
            glTranslatef(static_cast<float>(x) - 2.0f, static_cast<float>(y) + 3.0f, -3.0f + zLevel);
            glScalef(10.0f, 10.0f, 10.0f);
            glTranslatef(1.0f, 0.5f, 1.0f);
            glScalef(1.0f, 1.0f, -1.0f);
            glRotatef(210.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        }
        // block color tint from Item (ItemBlock) before renderBlockAsItem
        int blockColor = Item::itemsList[static_cast<std::size_t>(itemID)]->getColorFromDamage(damage, 0);
        float br = static_cast<float>(blockColor >> 16 & 0xFF) / 255.0f;
        float bg = static_cast<float>(blockColor >> 8 & 0xFF) / 255.0f;
        float bb = static_cast<float>(blockColor & 0xFF) / 255.0f;
        if (consoleHotbar)
        {
            // Console applies no Item color to the 3D tile path. 
            glColor4f(1.0f, 1.0f, 1.0f, guiAlpha);
        }
        else if (field_27004_a)
        {
            glColor4f(br, bg, bb, guiAlpha);
        }
        glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
        renderBlocks->useInventoryTint = field_27004_a;
        renderBlocks->consoleItemShade = consoleHotbar;
        if (consoleHotbar)
        {
            RenderHelper::guiItemShading = true;
            glDisable(2896);
        }
        renderBlocks->renderBlockAsItem(block, damage, 1.0f, guiAlpha);
        if (consoleHotbar)
        {
            glEnable(2896);
            RenderHelper::guiItemShading = false;
        }
        renderBlocks->consoleItemShade = false;
        renderBlocks->useInventoryTint = true;
        glPopMatrix();
    }
    else if (Item::itemsList[static_cast<std::size_t>(itemID)]->func_46058_c())
    {
        // multi-pass item (e.g. dyes, spawn eggs)
        glDisable(2896);
        renderengine->bindTexture(renderengine->getTexture("/gui/items.png"));
        for (int pass = 0; pass <= 1; pass++)
        {
            int passIcon = Item::itemsList[static_cast<std::size_t>(itemID)]->func_46057_a(damage, pass);
            int color = Item::itemsList[static_cast<std::size_t>(itemID)]->getColorFromDamage(damage, pass);
            float cr = static_cast<float>(color >> 16 & 0xFF) / 255.0f;
            float cg = static_cast<float>(color >> 8 & 0xFF) / 255.0f;
            float cb = static_cast<float>(color & 0xFF) / 255.0f;
            if (field_27004_a)
            {
                glColor4f(cr, cg, cb, guiAlpha);
            }
            renderTexturedQuad(x, y, (passIcon % 16) * 16, (passIcon / 16) * 16, 16, 16);
        }
        glEnable(2896);
    }
    else if (iconIndex >= 0)
    {
        // normal single-pass item
        glDisable(2896);
        if (itemID < 256)
        {
            renderengine->bindTexture(renderengine->getTexture("/terrain.png"));
        }
        else
        {
            renderengine->bindTexture(renderengine->getTexture("/gui/items.png"));
        }
        int color = Item::itemsList[static_cast<std::size_t>(itemID)]->getColorFromDamage(damage, 0);
        float cr = static_cast<float>(color >> 16 & 0xFF) / 255.0f;
        float cg = static_cast<float>(color >> 8 & 0xFF) / 255.0f;
        float cb = static_cast<float>(color & 0xFF) / 255.0f;
        if (field_27004_a)
        {
            glColor4f(cr, cg, cb, guiAlpha);
        }
        renderTexturedQuad(x, y, (iconIndex % 16) * 16, (iconIndex / 16) * 16, 16, 16);
        glEnable(2896);
    }
    glEnable(2884);
}

void RenderItem::renderItemIntoGUI(FontRenderer* fontrenderer, RenderEngine* renderengine, ItemStack* itemstack, int x, int y, bool hotbarIcon)
{
    if (itemstack == nullptr)
    {
        return;
    }

    if (itemstack->itemID < 256)
    {
        renderengine->bindTexture(renderengine->getTexture("/terrain.png"));
    }
    else
    {
        renderengine->bindTexture(renderengine->getTexture("/gui/items.png"));
    }

    if (hotbarIcon)
    {
        // The hotbar relies on the icon's depth plane for the glint mask, so
        // the icon has to write depth even if the HUD left the mask off.
        glDepthMask(true);
    }
    drawItemIntoGui(fontrenderer, renderengine, itemstack->itemID, itemstack->getItemDamage(), itemstack->getIconIndex(), x, y, hotbarIcon);

    if (itemstack != nullptr && itemstack->func_40713_r())
    {
        // Animated enchantment glint overlay.
        const bool depthConfined = glIsEnabled(2929) != 0;
        if (depthConfined)
        {
            glDepthFunc(514); // GL_EQUAL: only where the icon wrote its depth
        }
        glDisable(2896);
        glDepthMask(false);
        if (!depthConfined)
        {
            zLevel -= 50.0f;
        }
        glEnable(3042);
        float gr = 0.5f;
        float gg = 0.25f;
        float gb = 0.8f;
        const bool emulatedGlint = renderengine->bindEnchantmentGlint(gr, gg, gb);
        glBlendFunc(emulatedGlint ? 1 : 774, emulatedGlint ? 1 : 774);
        glColor4f(gr, gg, gb, 1.0f);
        // Console snaps the glint quad to physical pixels; Java draws it raw.
        const float glintPad = depthConfined ? 2.0f : 0.0f;
        float gx = static_cast<float>(x) - glintPad;
        float gy = static_cast<float>(y) - glintPad;
        float gw = 16.0f + glintPad * 2.0f;
        float gh = 16.0f + glintPad * 2.0f;
        snapGlintToPixels(gx, gy, gw, gh);
        func_40266_a(x * 0x19b4ca14 + y * 0x1eafff1, gx, gy, gw, gh, emulatedGlint);
        glBlendFunc(770, 771);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glDisable(3042);
        glDepthMask(true);
        if (!depthConfined)
        {
            zLevel += 50.0f;
        }
        else
        {
            glDepthFunc(515);
        }
        glEnable(2896);
    }

}

void RenderItem::renderTexturedQuad(int x, int y, int u0px, int v0px, int wpx, int hpx)
{
    float f = 0.00390625f;  // 1/256
    float f1 = 0.00390625f;
    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV((float)x, (float)(y + hpx), zLevel, (float)(u0px) * f, (float)(v0px + hpx) * f1);
    tessellator.addVertexWithUV((float)(x + wpx), (float)(y + hpx), zLevel, (float)(u0px + wpx) * f, (float)(v0px + hpx) * f1);
    tessellator.addVertexWithUV((float)(x + wpx), (float)y, zLevel, (float)(u0px + wpx) * f, (float)(v0px) * f1);
    tessellator.addVertexWithUV((float)x, (float)y, zLevel, (float)(u0px) * f, (float)(v0px) * f1);
    tessellator.draw();
}

void RenderItem::renderItemOverlayIntoGUI(FontRenderer* fontrenderer, RenderEngine* renderengine, ItemStack* itemstack, int x, int y, bool renderCount)
{
    (void)renderengine;

    if (itemstack == nullptr)
    {
        return;
    }

    // Stack count label (only when count > 1)
    if (renderCount && itemstack->stackSize > 1)
    {
        // guiAlpha carries the HUD "Interface Opacity" (1.0 everywhere else).
        // FontRenderer forces full opacity for alpha bytes 0-3, so clamp tiny
        // alphas and skip the label at 0 instead of snapping it opaque.
        const int countA = (guiAlpha <= 0.0f) ? 0 : std::max(4, static_cast<int>(guiAlpha * 255.0f));
        if (countA > 0)
        {
            std::string s = std::to_string(itemstack->stackSize);
            glDisable(2896);
            glDisable(2929);
            // X = i + 19 - 2 - width, Y = j + 6 + 3
            fontrenderer->drawStringWithShadow(s, x + 19 - 2 - fontrenderer->getStringWidth(s), y + 6 + 3, 0xFFFFFF | (countA << 24));
            glEnable(2896);
            glEnable(2929);
        }
    }

    int customWidth = 0;
    int customColour = 0;
    const bool customBar = itemstack->getItem() != nullptr && itemstack->getItem()->getCustomDamageBar(itemstack, customWidth, customColour);
    if (customBar || itemstack->isItemDamaged())
    {
        int k = customWidth;
        int l = 0;
        if (!customBar)
        {
            k = static_cast<int>(std::round(13.0 - (static_cast<double>(itemstack->getItemDamageForDisplay()) * 13.0) / static_cast<double>(itemstack->getMaxDamage())));
            l = static_cast<int>(std::round(255.0 - (static_cast<double>(itemstack->getItemDamageForDisplay()) * 255.0) / static_cast<double>(itemstack->getMaxDamage())));
        }
        if (customBar && k <= 0)
        {
            // An empty quiver draws no bar at all, not even the empty track.
            return;
        }
        glDisable(2896);
        glDisable(2929);
        glDisable(3553);
        Tessellator& tessellator = Tessellator::instance;
        int i1 = ((255 - l) << 16) | (l << 8);
        int j1 = (((255 - l) / 4) << 16) | 0x3f00;
        renderQuad(tessellator, x + 2, y + 13, 13, 2, 0);
        if (customBar)
        {
            renderQuad(tessellator, x + 2, y + 13, k, 1, customColour);
        }
        else
        {
            renderQuad(tessellator, x + 2, y + 13, 12, 1, j1);
            renderQuad(tessellator, x + 2, y + 13, k, 1, i1);
        }
        glEnable(3553);
        glEnable(2896);
        glEnable(2929);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }
}

void RenderItem::renderItemOverlayIntoGUI(FontRenderer* fontrenderer, RenderEngine* renderengine, ItemStack* itemstack, int x, int y, const std::string& altText)
{
    (void)renderengine;

    if (itemstack == nullptr)
    {
        return;
    }

    if (!altText.empty())
    {
        glDisable(2896);
        glDisable(2929);
        glDisable(3042);
        fontrenderer->drawStringWithShadow(altText, x + 19 - fontrenderer->getStringWidth(altText), y + 6, 0xFFFFFF);
        glEnable(2929);
        glEnable(2896);
        return;
    }

    // Fall back to the no-altText version for stack count / durability bar
    renderItemOverlayIntoGUI(fontrenderer, renderengine, itemstack, x, y);
}

void RenderItem::func_40266_a(int seed, float x, float y, float w, float h, bool additive)
{
    (void)seed;
    for (int pass = 0; pass < 2; pass++)
    {
        glBlendFunc(additive ? 1 : 768, 1);
        float f = 0.00390625f;
        float f1 = 0.00390625f;
        float f2 = (static_cast<float>(currentTimeMillis() % (long)(3000 + pass * 1873)) / (3000.0f + (float)(pass * 1873))) * 256.0f;
        float f3 = 0.0f;
        Tessellator& tessellator = Tessellator::instance;
        float f4 = 4.0f;
        if (pass == 1)
        {
            f4 = -1.0f;
        }
        tessellator.startDrawingQuads();
        tessellator.addVertexWithUV(x + 0.0f, y + h, zLevel, (f2 + h * f4) * f, (f3 + h) * f1);
        tessellator.addVertexWithUV(x + w, y + h, zLevel, (f2 + w + h * f4) * f, (f3 + h) * f1);
        tessellator.addVertexWithUV(x + w, y + 0.0f, zLevel, (f2 + w) * f, (f3 + 0.0f) * f1);
        tessellator.addVertexWithUV(x + 0.0f, y + 0.0f, zLevel, (f2 + 0.0f) * f, (f3 + 0.0f) * f1);
        tessellator.draw();
    }
}

void RenderItem::renderQuad(Tessellator& tessellator, int i, int j, int k, int l, int i1)
{
    tessellator.startDrawingQuads();
    tessellator.setColorOpaque_I(i1);
    tessellator.addVertex((float)(i + 0), (float)(j + 0), 0.0f);
    tessellator.addVertex((float)(i + 0), (float)(j + l), 0.0f);
    tessellator.addVertex((float)(i + k), (float)(j + l), 0.0f);
    tessellator.addVertex((float)(i + k), (float)(j + 0), 0.0f);
    tessellator.draw();
}

void RenderItem::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    doRenderItem(static_cast<EntityItem*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine

