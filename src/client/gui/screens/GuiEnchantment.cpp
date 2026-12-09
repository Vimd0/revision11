#include "client/gui/screens/GuiEnchantment.h"
#include "client/Minecraft.h"
#include "world/inventory/ContainerEnchantment.h"
#include "world/item/enchantment/EnchantmentNameParts.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "client/gui/FontRenderer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "client/model/ModelBook.h"
#include "client/gamemode/PlayerController.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderHelper.h"
#include "client/gui/ScaledResolution.h"
#include "client/renderer/entity/EntityRenderer.h"
#include "world/inventory/Slot.h"
#include "locale/StatCollector.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "platform/GL.h"

#include <cmath>
#include <string>

namespace RevisionEngine
{

ModelBook* GuiEnchantment::field_40220_w = nullptr;

GuiEnchantment::GuiEnchantment(InventoryPlayer* inventoryplayer, World* world, int i, int j, int k) : GuiContainer(new ContainerEnchantment(inventoryplayer, world, i, j, k)), field_40227_h(0), field_40229_i(0.0f), field_40225_j(0.0f), field_40226_k(0.0f), field_40223_l(0.0f), field_40224_m(0.0f), field_40221_n(0.0f), field_40222_o(nullptr), field_40230_x(new util::Random())
{
    if (field_40220_w == nullptr)
    {
        field_40220_w = new ModelBook();
    }
    containerEnchantment = static_cast<ContainerEnchantment*>(inventorySlots);
}

void GuiEnchantment::onGuiClosed()
{
    GuiContainer::onGuiClosed();
}

void GuiEnchantment::updateScreen()
{
    GuiContainer::updateScreen();
    updateBook();
}

void GuiEnchantment::mouseClicked(int i, int j, int k)
{
    GuiContainer::mouseClicked(i, j, k);
    int l = (width - xSize) / 2;
    int i1 = (height - ySize) / 2;
    for (int j1 = 0; j1 < 3; j1++)
    {
        int k1 = i - (l + 60);
        int l1 = j - (i1 + 14 + 19 * j1);
        if (k1 >= 0 && l1 >= 0 && k1 < 108 && l1 < 19 &&
            containerEnchantment->enchantItem(mc->thePlayer, j1))
        {
            mc->playerController->func_40593_a(containerEnchantment->windowId, j1);
        }
    }
}

void GuiEnchantment::drawGuiContainerForegroundLayer(int, int)
{
    mc->fontRenderer->drawString("Enchant", 12, 6, 0x404040);
    mc->fontRenderer->drawString("Inventory", 8, (ySize - 96) + 2, 0x404040);
}

void GuiEnchantment::drawGuiContainerBackgroundLayer(float f, int i, int j)
{
    int k = mc->renderEngine->getTexture("/gui/enchant.png");
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(k);
    int l = (width - xSize) / 2;
    int i1 = (height - ySize) / 2;
    drawTexturedModalRect(l, i1, 0, 0, xSize, ySize);

    // 3D book rendering
    glPushMatrix();
    glMatrixMode(5889);
    glPushMatrix();
    glLoadIdentity();
    ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    // Stay inside the Pixel Density reduced pass: express the book viewport in
    // the current (possibly downscaled) render buffer, not the full window.
    const float renderScale = (mc->displayWidth > 0) ? static_cast<float>(mc->entityRenderer->renderWidth) / static_cast<float>(mc->displayWidth) : 1.0f;
    glViewport(static_cast<int>(((scaledresolution.getScaledWidth() - 320) / 2) * scaledresolution.scaleFactor * renderScale), static_cast<int>(((scaledresolution.getScaledHeight() - 240) / 2) * scaledresolution.scaleFactor * renderScale), static_cast<int>(320 * scaledresolution.scaleFactor * renderScale), static_cast<int>(240 * scaledresolution.scaleFactor * renderScale));
    glTranslatef(-0.34f, 0.23f, 0.0f);
    platform::gluPerspective(90.0f, 1.333333f, 9.0f, 80.0f);
    float f1 = 1.0f;
    glMatrixMode(5888);
    glLoadIdentity();
    RenderHelper::enableStandardItemLighting();
    glTranslatef(0.0f, 3.3f, -16.0f);
    glScalef(f1, f1, f1);
    float f2 = 5.0f;
    glScalef(f2, f2, f2);
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/item/book.png"));
    glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
    float f3 = field_40221_n + (field_40224_m - field_40221_n) * f;
    glTranslatef((1.0f - f3) * 0.2f, (1.0f - f3) * 0.1f, (1.0f - f3) * 0.25f);
    glRotatef(-(1.0f - f3) * 90.0f - 90.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    float f4 = field_40225_j + (field_40229_i - field_40225_j) * f + 0.25f;
    float f5 = field_40225_j + (field_40229_i - field_40225_j) * f + 0.75f;
    f4 = (f4 - static_cast<float>(util::MathHelper::func_40346_b(static_cast<double>(f4)))) * 1.6f - 0.3f;
    f5 = (f5 - static_cast<float>(util::MathHelper::func_40346_b(static_cast<double>(f5)))) * 1.6f - 0.3f;
    if (f4 < 0.0f) f4 = 0.0f;
    if (f5 < 0.0f) f5 = 0.0f;
    if (f4 > 1.0f) f4 = 1.0f;
    if (f5 > 1.0f) f5 = 1.0f;
    glEnable(32826);
    field_40220_w->render(nullptr, 0.0f, f4, f5, f3, 0.0f, 0.0625f);
    glDisable(32826);
    RenderHelper::disableStandardItemLighting();
    glMatrixMode(5889);
    glViewport(0, 0, mc->entityRenderer->renderWidth, mc->entityRenderer->renderHeight);
    glPopMatrix();
    glMatrixMode(5888);
    glPopMatrix();
    RenderHelper::disableStandardItemLighting();
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(k);

    EnchantmentNameParts::field_40253_a->func_40250_a(containerEnchantment->nameSeed);

    for (int j1 = 0; j1 < 3; j1++)
    {
        std::string s = EnchantmentNameParts::field_40253_a->func_40249_a();
        zLevel = 0.0f;
        mc->renderEngine->bindTexture(k);
        int k1 = containerEnchantment->enchantLevels[j1];
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

        if (k1 == 0)
        {
            drawTexturedModalRect(l + 60, i1 + 14 + 19 * j1, 0, 185, 108, 19);
            continue;
        }

        std::string s1 = std::to_string(k1);
        FontRenderer* fontrenderer = mc->standardGalacticFontRenderer;
        int l1 = 0x685E4A;

        if (mc->thePlayer->playerLevel < k1 && !mc->thePlayer->capabilities->depleteBuckets)
        {
            drawTexturedModalRect(l + 60, i1 + 14 + 19 * j1, 0, 185, 108, 19);
            fontrenderer->drawSplitString(s, l + 62, i1 + 16 + 19 * j1, 104, (l1 & 0xFEFEFE) >> 1);
            fontrenderer = mc->fontRenderer;
            l1 = 0x407F10;
            fontrenderer->drawStringWithShadow(s1, (l + 62 + 104) - fontrenderer->getStringWidth(s1), i1 + 16 + 19 * j1 + 7, l1);
            continue;
        }

        int i2 = i - (l + 60);
        int j2 = j - (i1 + 14 + 19 * j1);
        if (i2 >= 0 && j2 >= 0 && i2 < 108 && j2 < 19)
        {
            drawTexturedModalRect(l + 60, i1 + 14 + 19 * j1, 0, 204, 108, 19);
            l1 = 0xFFFF80;
        }
        else
        {
            drawTexturedModalRect(l + 60, i1 + 14 + 19 * j1, 0, 166, 108, 19);
        }
        fontrenderer->drawSplitString(s, l + 62, i1 + 16 + 19 * j1, 104, l1);
        fontrenderer = mc->fontRenderer;
        l1 = 0x80FF20;
        fontrenderer->drawStringWithShadow(s1, (l + 62 + 104) - fontrenderer->getStringWidth(s1), i1 + 16 + 19 * j1 + 7, l1);
    }
}

void GuiEnchantment::updateBook()
{
    ItemStack* itemstack = inventorySlots->getSlot(0)->getStack();
    if (!ItemStack::areItemStacksEqual(itemstack, field_40222_o))
    {
        field_40222_o = itemstack;
        do
        {
            field_40226_k += field_40230_x->nextInt(4) - field_40230_x->nextInt(4);
        }
        while (field_40229_i <= field_40226_k + 1.0f && field_40229_i >= field_40226_k - 1.0f);
    }
    field_40227_h++;
    field_40225_j = field_40229_i;
    field_40221_n = field_40224_m;
    bool flag = false;
    for (int i = 0; i < 3; i++)
    {
        if (containerEnchantment->enchantLevels[i] != 0)
        {
            flag = true;
        }
    }
    if (flag)
    {
        field_40224_m += 0.2f;
    }
    else
    {
        field_40224_m -= 0.2f;
    }
    if (field_40224_m < 0.0f) field_40224_m = 0.0f;
    if (field_40224_m > 1.0f) field_40224_m = 1.0f;
    float f = (field_40226_k - field_40229_i) * 0.4f;
    float f1 = 0.2f;
    if (f < -f1) f = -f1;
    if (f > f1) f = f1;
    field_40223_l += (f - field_40223_l) * 0.9f;
    field_40229_i = field_40229_i + field_40223_l;
}

} // namespace RevisionEngine
