#include "client/gui/screens/GuiIngame.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockPortal.h"
#include "client/gui/screens/ChatClickData.h"
#include "client/gui/screens/ChatLine.h"
#include "world/entity/monster/EntityDragon.h"
#include "world/entity/monster/EntityGiantZombie.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "client/renderer/entity/EntityRenderer.h"
#include "client/gui/FontRenderer.h"
#include "world/entity/player/FoodStats.h"
#include "client/gui/screens/GuiChat.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/item/potion/Potion.h"
#include "client/gamemode/PlayerController.h"
#include "client/renderer/OpenGlHelper.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/entity/RenderItem.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/renderer/entity/RenderDragon.h"
#include "client/renderer/entity/RenderGiantZombie.h"
#include "client/gui/ScaledResolution.h"
#include "locale/StringTranslate.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"
#include "util/EnvironmentMode.h"
#include "util/MovingObjectPosition.h"
#include "util/Random.h"

#include "client/Minecraft.h"
#include "platform/GL.h"
#include "platform/SystemMemory.h"
#include "util/MathHelper.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace RevisionEngine
{

namespace
{

int ceilingFloatInt(float f)
{
    const int i = static_cast<int>(f);
    return f > static_cast<float>(i) ? i + 1 : i;
}

constexpr float consoleHudTextScale = 2.0f / 3.0f;

void drawConsoleHudString(FontRenderer* fontrenderer, const std::string& string, float x, float y, int color)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(consoleHudTextScale, consoleHudTextScale, 1.0f);
    fontrenderer->drawStringWithShadow(string, 0, 0, color);
    glPopMatrix();
}

std::string trimString(const std::string& s)
{
    std::size_t start = 0;
    while (start < s.size() && static_cast<unsigned char>(s[start]) <= 0x20)
    {
        start++;
    }
    std::size_t end = s.size();
    while (end > start && static_cast<unsigned char>(s[end - 1]) <= 0x20)
    {
        end--;
    }
    return s.substr(start, end - start);
}

// Replicates java.awt.Color.HSBtoRGB (bit-identical float math, same op
int hsbToRgb(float hue, float saturation, float brightness)
{
    int r = 0;
    int g = 0;
    int b = 0;
    if (saturation == 0.0f)
    {
        r = g = b = static_cast<int>(brightness * 255.0f + 0.5f);
    }
    else
    {
        const float h = (hue - static_cast<float>(std::floor(hue))) * 6.0f;
        const float f = h - static_cast<float>(std::floor(h));
        const float p = brightness * (1.0f - saturation);
        const float q = brightness * (1.0f - saturation * f);
        const float t = brightness * (1.0f - (saturation * (1.0f - f)));
        switch (static_cast<int>(h))
    {
        case 0:
            r = static_cast<int>(brightness * 255.0f + 0.5f);
            g = static_cast<int>(t * 255.0f + 0.5f);
            b = static_cast<int>(p * 255.0f + 0.5f);
            break;
        case 1:
            r = static_cast<int>(q * 255.0f + 0.5f);
            g = static_cast<int>(brightness * 255.0f + 0.5f);
            b = static_cast<int>(p * 255.0f + 0.5f);
            break;
        case 2:
            r = static_cast<int>(p * 255.0f + 0.5f);
            g = static_cast<int>(brightness * 255.0f + 0.5f);
            b = static_cast<int>(t * 255.0f + 0.5f);
            break;
        case 3:
            r = static_cast<int>(p * 255.0f + 0.5f);
            g = static_cast<int>(q * 255.0f + 0.5f);
            b = static_cast<int>(brightness * 255.0f + 0.5f);
            break;
        case 4:
            r = static_cast<int>(t * 255.0f + 0.5f);
            g = static_cast<int>(p * 255.0f + 0.5f);
            b = static_cast<int>(brightness * 255.0f + 0.5f);
            break;
        case 5:
            r = static_cast<int>(brightness * 255.0f + 0.5f);
            g = static_cast<int>(p * 255.0f + 0.5f);
            b = static_cast<int>(q * 255.0f + 0.5f);
            break;
        default:
            break;
        }
    }
    return static_cast<int>(0xff000000U | (static_cast<unsigned>(r) << 16) | (static_cast<unsigned>(g) << 8) | static_cast<unsigned>(b));
}

void getProcessMemory(std::uint64_t& maxMemory, std::uint64_t& totalMemory, std::uint64_t& freeMemory)
{
    platform::getProcessMemory(maxMemory, totalMemory, freeMemory);
}

} // namespace

RenderItem GuiIngame::itemRenderer;

GuiIngame::GuiIngame(client::Minecraft* minecraft) : chatMessageList(), mc(minecraft), updateCounter(0), recordPlaying(""), recordPlayingUpFor(0), recordIsPlaying(false), prevVignetteBrightness(1.0f), animatedCharacterTimer(0), hudAlpha(1.0f), hudOpacityTimer(0), lastSelectedSlot(-1), lastHotbarSelectionSequence(0), remainingHighlightTicks(0), highlightingItemStack(nullptr), damageGuiPartialTime(0.0f), field_933_a(""), sentMessages(), chatLines(), scrollOffset(0), isScrolled(false)
{
    rand = new RevisionEngine::util::Random();
}

GuiIngame::~GuiIngame()
{
    delete rand;
    for (ChatLine* line : chatMessageList)
    {
        delete line;
    }
    chatMessageList.clear();
    for (ChatLine* line : chatLines)
    {
        delete line;
    }
    chatLines.clear();
}

void GuiIngame::renderGameOverlay(float f, bool flag, int i, int j)
{
    (void)flag; (void)i; (void)j;
    ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    int k = scaledresolution.getScaledWidth();
    int l = scaledresolution.getScaledHeight();
    FontRenderer* fontrenderer = mc->fontRenderer;
    mc->entityRenderer->setupOverlayRendering();
    glEnable(3042);

    const bool consoleUI = mc->gameSettings->uiTheme == 1;
    const bool pocketUI = mc->gameSettings->uiTheme == 2;
    const bool legacyUI = mc->theWorld != nullptr && mc->theWorld->usesLegacyFeatureRules();
    hudAlpha = mc->gameSettings->interfaceOpacity;
    if (hudOpacityTimer > 0 && hudAlpha < 1.0f)
    {
        if (hudOpacityTimer < 10)
        {
            const float step = (1.0f - hudAlpha) / 10.0f;
            hudAlpha = 1.0f - static_cast<float>(10 - hudOpacityTimer) * step;
        }
        else
        {
            hudAlpha = 1.0f;
        }
    }

    // FontRenderer forces full opacity when the colour's alpha byte is 0-3,
    // which snapped HUD text back to opaque for settings in (0%, ~1%]. Clamp
    // tiny-but-nonzero alphas to 4/255 and skip text draws entirely at 0.
    const int hudAlphaByte = (hudAlpha <= 0.0f) ? 0 : std::max(4, static_cast<int>(hudAlpha * 255.0f));

    // Console uses vertical layout: hotbar top = l - l/20 - l/10
    // Every HUD element keeps the exact Java geometry, anchored to hudTop.
    int hudShift = 0;
    if (consoleUI)
    {
        const int consoleHotbarTop = l / 20 + l / 10;
        hudShift = (consoleHotbarTop - 22) > 0 ? (consoleHotbarTop - 22) : 0;
    }
    const int hudTop = l - hudShift;
    // Top edge of the hotbar. The console and Java layouts both anchor it 22
    // units above hudTop, and every status row below is measured from there.
    const int hotbarTop = hudTop - 22;

    // Console places the status elements one pixel above the Java geometry.
    // Java uses -39/-49/-29, so the console theme shifts up by one.
    const int statusShift = consoleUI ? 1 : 0;

    // Vignette requires fancy graphics; when it (or the vignette option) is
    // off, fall back to the standard HUD blend function.
    if (RevisionEngine::client::Minecraft::isFancyGraphicsEnabled() && mc->thePlayer != nullptr && mc->gameSettings->vignette)
    {
        renderVignette(mc->thePlayer->getEntityBrightness(f), k, l);
    }
    else
    {
        glBlendFunc(770, 771);
    }

    // Pumpkin blur
    if (mc->thePlayer != nullptr &&
        mc->gameSettings->thirdPersonView == 0 &&
        mc->thePlayer->inventory->armorInventory[3] != nullptr &&
        mc->thePlayer->inventory->armorInventory[3]->itemID == Block::pumpkin->blockID)
    {
        renderPumpkinBlur(k, l);
    }

    // Portal overlay
    if (mc->thePlayer != nullptr && !mc->thePlayer->isPotionActive(Potion::confusion))
    {
        float portalTime = mc->thePlayer->prevTimeInPortal +
            (mc->thePlayer->timeInPortal - mc->thePlayer->prevTimeInPortal) * f;
        if (portalTime > 0.0f)
        {
            renderPortalOverlay(portalTime, k, l);
        }
    }

    if (mc->thePlayer != nullptr && !mc->playerController->func_35643_e())
    {
        glColor4f(1.0f, 1.0f, 1.0f, hudAlpha);
        InventoryPlayer* inventoryplayer = mc->thePlayer->inventory;
        zLevel = -90.0f;
        const bool touchUi = mc->gameSettings->touchscreen;
        // Touch reserves the tenth cell for the "more items" inventory button,
        const bool controllerHud = touchUi && mc->isControllerActive();
        const int hotbarCellCount = controllerHud ? TouchControls::ItemSlotCount : TouchControls::MaxSlots;
        const int hotbarItemCount = touchUi ? TouchControls::ItemSlotCount : 9;
        const int hotbarWidth = touchUi ? 2 + hotbarCellCount * 20 : 182;
        const int hotbarX = k / 2 - hotbarWidth / 2;
        const int barY = hotbarTop;
        const bool pocketOpaqueHotbar = pocketUI && util::EnvironmentMode::isPocket();
        const bool opaqueHotbar = consoleUI || pocketOpaqueHotbar;
        const float pocketHotbarAlpha = pocketOpaqueHotbar ? hudAlpha : 0.65f * hudAlpha;
        const float hotbarFaceAlpha = pocketUI ? pocketHotbarAlpha : hudAlpha;
        const float hotbarContentAlpha = hudAlpha;
        int hotbarTexture = -1;
        if (opaqueHotbar)
        {
            hotbarTexture = mc->renderEngine->getOpaqueHotbarTexture();
        }
        if (hotbarTexture < 0)
        {
            hotbarTexture = mc->renderEngine->getTexture("/gui/gui.png");
        }
        glDisable(2929);
        mc->renderEngine->bindTexture(hotbarTexture);
        glEnable(3042);
        glBlendFunc(770, 771);
        if (pocketUI || opaqueHotbar)
        {
            glEnable(3008);  // GL_ALPHA_TEST
            glAlphaFunc(516, 0.01f);
        }
        glColor4f(1.0f, 1.0f, 1.0f, hotbarFaceAlpha);
        const int baseBarWidth = hotbarWidth < 182 ? hotbarWidth : 182;
        drawTexturedModalRect(hotbarX, barY, 0, 0, baseBarWidth, 22);
        if (hotbarWidth > 182)
        {
            // Add a ten-cell touch bar.
            const int tailWidth = hotbarWidth - 182 + 2;
            drawTexturedModalRect(hotbarX + 180, barY, 182 - tailWidth, 0, tailWidth, 22);
        }
        if (consoleUI || pocketUI)
        {
            glEnable(3008);  // GL_ALPHA_TEST
        }
        const int heldHotbarSlot = touchUi ? mc->touchControls.heldHotbarSlot() : -1;
        const float dropProgress = touchUi ? mc->touchControls.hotbarDropProgress() : 0.0f;
        if (touchUi && heldHotbarSlot >= 0 && heldHotbarSlot < hotbarItemCount &&
            inventoryplayer->mainInventory[heldHotbarSlot] != nullptr)
        {
            const int fillX = hotbarX + 3 + heldHotbarSlot * 20;
            const int fillBottom = barY + 19;
            const int fillH = static_cast<int>(17.0f * dropProgress);
            const int fillAlpha = static_cast<int>(0x80 * hudAlpha);
            if (fillH > 0 && fillAlpha > 0)
            {
                glEnable(3042);
                glBlendFunc(770, 771);
                drawRect(fillX, fillBottom - fillH, fillX + 16, fillBottom,
                    (fillAlpha << 24) | 0x0000ff00);
            }
        }
        if (inventoryplayer->currentItem >= 0 && inventoryplayer->currentItem < hotbarItemCount)
        {
            const bool greenHeldSlot = touchUi && heldHotbarSlot >= 0 && heldHotbarSlot < hotbarItemCount && inventoryplayer->mainInventory[heldHotbarSlot] != nullptr && dropProgress >= 3.0f / 40.0f;
            // The selection sprite fades with the same alpha as the bar so
            // the outline follows Interface Opacity on every theme.
            glEnable(3042);
            glBlendFunc(770, 771);
            const float outlineAlpha = hotbarFaceAlpha;
            if (greenHeldSlot)
            {
                glColor4f(0.0f, 1.0f, 0.0f, outlineAlpha);
            }
            else
            {
                glColor4f(1.0f, 1.0f, 1.0f, outlineAlpha);
            }
            drawTexturedModalRect((hotbarX - 1) + inventoryplayer->currentItem * 20, barY - 1, 0, 22, 24, 22);
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        }
        glEnable(2929);
        glEnable(3042);
        glBlendFunc(770, 771);

        // Crosshair from /gui/icons.png, faded with "Interface Opacity".
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/icons.png"));
        glEnable(3042);
        glEnable(3008);
        glAlphaFunc(516, 0.1f);
        if (consoleUI)
        {
            glBlendFunc(770, 771);
            glColor4f(1.0f, 1.0f, 1.0f, hudAlpha);
        }
        else
        {
            glBlendFunc(775, 769);
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        }
        ItemStack* currentItem = mc->thePlayer != nullptr && mc->thePlayer->inventory != nullptr ? mc->thePlayer->inventory->getCurrentItem() : nullptr;
        ItemStack* useItem = mc->thePlayer != nullptr ? mc->thePlayer->getItemInUse() : nullptr;
        const bool usingBow = currentItem != nullptr && useItem == currentItem && currentItem->getItem() == Item::bow;
        if (!touchUi || mc->useSplitControls() || usingBow)
        {
            drawTexturedModalRect(k / 2 - 7, l / 2 - 7, 0, 0, 16, 16);
        }
        // Restore the HUD alpha for the status icons/bar.
        glBlendFunc(770, 771);
        glColor4f(1.0f, 1.0f, 1.0f, hudAlpha);

        renderBossHealth();

        // Hotbar icons
        if (mc->playerController->shouldDrawHUD())
        {
            // Hearts
            int health = mc->thePlayer->getEntityHealth();
            int healthPrev = mc->thePlayer->prevHealth;
            const bool legacyPocketLayout = legacyUI && pocketUI;
            const bool legacyTouchLayout = legacyUI && touchUi && !pocketUI;
            const int legacyHeartTop = hotbarTop - 10;
            const int legacyAirTop = hotbarTop - 19;
            int heartsLeft = legacyPocketLayout ? 2 : (legacyTouchLayout ? hotbarX : (legacyUI ? k / 2 - 91 : (pocketUI ? 2 : k / 2 - 91)));
            int heartsTop = legacyPocketLayout ? 2 : (legacyUI ? legacyHeartTop : (pocketUI ? 2 : hudTop - 39 - statusShift));
            bool isPoisoned = mc->thePlayer->isPotionActive(Potion::poison);
            bool isRegen = mc->thePlayer->isPotionActive(Potion::regeneration);

            // Heartbeat animation flag
            bool heartbeat = (mc->thePlayer->heartsLife / 3) % 2 == 1;
            if (mc->thePlayer->heartsLife < 10) heartbeat = false;

            // Regen bounce index
            int regenIdx = -1;
            if (isRegen)
            {
                regenIdx = updateCounter % 25;
            }

            // Health shake when low
            rand->setSeed(updateCounter * 0x4c627);

            for (int idx = 0; idx < 10; idx++)
            {
                int hx = heartsLeft + idx * 8;
                int hy = heartsTop;

                // Poison offset
                int l11 = 16;
                if (isPoisoned)
                {
                    l11 += 36;
                }

                // Heartbeat animation offset
                int k12 = heartbeat ? 1 : 0;

                // Hardcore offset
                int hardcoreOffset = 0;
                if (!legacyUI && mc->theWorld != nullptr && mc->theWorld->getWorldInfo()->isHardcoreModeEnabled())
                {
                    hardcoreOffset = 5;
                }

                // Low health shake
                if (health <= 4)
                {
                    hy += rand->nextInt(2);
                }

                // Regen bounce
                if (idx == regenIdx)
                {
                    hy -= 2;
                }

                // Draw heart background
                drawTexturedModalRect(hx, hy, 16 + k12 * 9, 9 * hardcoreOffset, 9, 9);

                // Draw old-health overlay (hurt flash)
                if (heartbeat)
                {
                    if (idx * 2 + 1 < healthPrev)
                    {
                        drawTexturedModalRect(hx, hy, l11 + 54, 9 * hardcoreOffset, 9, 9);
                    }
                    if (idx * 2 + 1 == healthPrev)
                    {
                        drawTexturedModalRect(hx, hy, l11 + 63, 9 * hardcoreOffset, 9, 9);
                    }
                }

                // Draw current health
                if (idx * 2 + 1 < health)
                {
                    drawTexturedModalRect(hx, hy, l11 + 36, 9 * hardcoreOffset, 9, 9);
                }
                if (idx * 2 + 1 == health)
                {
                    drawTexturedModalRect(hx, hy, l11 + 45, 9 * hardcoreOffset, 9, 9);
                }
            }

            // Armor
            int armorValue = mc->thePlayer->getTotalArmorValue();
            int armorTop = legacyPocketLayout ? 2 : (legacyUI ? legacyHeartTop : (pocketUI ? 12 : hudTop - 39 - 10 - statusShift));  // j9 = k8 - 10
            if (armorValue > 0)
            {
                for (int idx = 0; idx < 10; idx++)
                {
                    int hx;
                    if (legacyPocketLayout)
                    {
                        // Pocket: armor starts at x = hearts + 80 + 4.
                        hx = 86 + idx * 8;
                    }
                    else if (legacyTouchLayout)
                    {
                        hx = hotbarX + hotbarWidth - 9 - idx * 8;
                    }
                    else if (legacyUI)
                    {
                        hx = k / 2 + 91 - idx * 8 - 9;
                    }
                    else if (pocketUI)
                    {
                        hx = 2 + idx * 8;
                    }
                    else
                    {
                        hx = heartsLeft + idx * 8;
                    }
                    if (idx * 2 + 1 < armorValue)
                    {
                        drawTexturedModalRect(hx, armorTop, 34, 9, 9, 9);
                    }
                    else if (idx * 2 + 1 == armorValue)
                    {
                        if (legacyUI && !pocketUI)
                        {
                            drawTexturedModalRect(hx, armorTop, 34, 9, 9, 9, -9, 9);
                        }
                        else
                        {
                            drawTexturedModalRect(hx, armorTop, 25, 9, 9, 9);
                        }
                    }
                    else if (idx * 2 + 1 > armorValue)
                    {
                        drawTexturedModalRect(hx, armorTop, 16, 9, 9, 9);
                    }
                }
            }

            // Food bar
            int foodLevel = mc->thePlayer->getFoodStats()->getFoodLevel();
            int foodRight = pocketUI ? (k - 2) : k / 2 + 91;  // j7 = hotbar right

            for (int idx = 0; idx < 10 && !legacyUI; idx++)
            {
                int hx = foodRight - idx * 8 - 9;  // l13 = j7 - i11 * 8 - 9

                // Food saturation wobble
                int foodY = pocketUI ? 2 : heartsTop;
                if (mc->thePlayer->getFoodStats()->getFoodSaturationLevel() <= 0.0f && updateCounter % (foodLevel * 3 + 1) == 0)
                {
                    foodY += rand->nextInt(3) - 1;
                }

                // Hunger poison offset
                int l12 = 16;
                int byte4 = 0;
                if (mc->thePlayer->isPotionActive(Potion::hunger))
                {
                    l12 += 36;
                    byte4 = 13;
                }

                // Draw food background
                drawTexturedModalRect(hx, foodY, 16 + byte4 * 9, 27, 9, 9);

                // Draw current food
                if (idx * 2 + 1 < foodLevel)
                {
                    drawTexturedModalRect(hx, foodY, l12 + 36, 27, 9, 9);
                }
                if (idx * 2 + 1 == foodLevel)
                {
                    drawTexturedModalRect(hx, foodY, l12 + 45, 27, 9, 9);
                }
            }

            // Air bubbles
            if (mc->thePlayer->isInsideOfMaterial(Material::water))
            {
                int airSupply = mc->thePlayer->getAir();
                int fullBubbles = static_cast<int>(std::ceil((static_cast<double>(airSupply - 2) * 10.0) / 300.0));
                int totalBubbles = static_cast<int>(std::ceil((static_cast<double>(airSupply) * 10.0) / 300.0)) - fullBubbles;
                int airY = legacyPocketLayout ? 12 : (legacyUI ? legacyAirTop : (pocketUI ? 12 : hudTop - 49 - statusShift));  // Java: j9 = (l-39) - 10 = l - 49
                for (int idx = 0; idx < fullBubbles + totalBubbles; idx++)
                {
                    int ax;
                    if (legacyPocketLayout)
                    {
                        ax = 2 + idx * 8;
                    }
                    else if (legacyTouchLayout)
                    {
                        ax = hotbarX + idx * 8;
                    }
                    else if (legacyUI)
                    {
                        ax = k / 2 - 91 + idx * 8;
                    }
                    else if (pocketUI)
                    {
                        ax = k - 2 - idx * 8 - 9;
                    }
                    else
                    {
                        ax = foodRight - idx * 8 - 9;
                    }
                    if (idx < fullBubbles)
                    {
                        drawTexturedModalRect(ax, airY, 16, 18, 9, 9);
                    }
                    else
                    {
                        drawTexturedModalRect(ax, airY, 25, 18, 9, 9);
                    }
                }
            }

            // XP bar
            mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/icons.png"));
            int xpBarCap = mc->thePlayer->xpBarCap();
            if (xpBarCap > 0 && !legacyUI)
            {
                int xpBarX = k / 2 - 91;
                int xpBarWidth = static_cast<int>(mc->thePlayer->currentXP * static_cast<float>(182 + 1));
                int xpBarY = (hudTop - 32) + 3 - statusShift;  // l9 = (l - 32) + 3 = l - 29
                // Depth off: the fill below shares z with the background.
                glDisable(2929);
                drawTexturedModalRect(xpBarX, xpBarY, 0, 64, 182, 5);
                if (xpBarWidth > 0)
                {
                    drawTexturedModalRect(xpBarX, xpBarY, 0, 69, xpBarWidth, 5);
                }
                glEnable(2929);
            }

            // Restore icons.png for crosshair area
            mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/icons.png"));
        }

        // Hotbar items. Pocket + Pocket keeps the whole bar opaque; other
        // themes fade the icons with "Interface Opacity".
        glEnable(3042);
        glBlendFunc(770, 771);
        glEnable(32826);
        RenderHelper::func_41089_c();
        itemRenderer.guiAlpha = hotbarContentAlpha;
        Tessellator::setColorAlphaMultiplier(hotbarContentAlpha);
        for (int slot = 0; slot < hotbarItemCount; slot++)
        {
            int sx = hotbarX + 3 + slot * 20;
            int sy = hudTop - 16 - 3;
            renderInventorySlot(slot, sx, sy, f);
        }
        itemRenderer.guiAlpha = 1.0f;
        Tessellator::setColorAlphaMultiplier(1.0f);
        RenderHelper::disableStandardItemLighting();
        glDisable(32826);

        // Touch uses terrain tile 13|13 as the "more items" glyph in the ninth cell.
        if (touchUi && !controllerHud)
        {
            mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/terrain.png"));
            glDisable(2929);
            glEnable(3042);
            glBlendFunc(770, 771);
            glColor4f(1.0f, 1.0f, 1.0f, hotbarContentAlpha);
            drawTexturedModalRect(hotbarX + 3 + TouchControls::InventorySlot * 20, hudTop - 16 - 3, 13 * 16, 13 * 16, 16, 16);
            glColor4f(1.0f, 1.0f, 1.0f, hotbarContentAlpha);
            glEnable(2929);
        }
    }

    if (mc->gameSettings->touchscreen && mc->currentScreen == nullptr)
    {
        renderTouchControls(k, l);
    }

    // Sleep overlay
    if (mc->thePlayer != nullptr && mc->thePlayer->getSleepTimer() > 0)
    {
        glDisable(2929);
        glDisable(3008);
        int i1 = mc->thePlayer->getSleepTimer();
        float f3 = static_cast<float>(i1) / 100.0f;
        if (f3 > 1.0f)
        {
            f3 = 1.0f - static_cast<float>(i1 - 100) / 10.0f;
        }
        int j2 = static_cast<int>(220.0f * f3) << 24 | 0x101020;
        drawRect(0, 0, k, l, j2);
        glEnable(3008);
        glEnable(2929);
    }

    // XP level number (1.5.2: func_78763_f() gate is true for the MP/SP host
    // controller, so the level renders in every game mode — creative included).
    const bool pocketCreative = pocketUI && mc->thePlayer != nullptr && mc->thePlayer->capabilities != nullptr && mc->thePlayer->capabilities->depleteBuckets;
    if (mc->thePlayer != nullptr && mc->thePlayer->playerLevel > 0 && hudAlphaByte > 0 && !pocketCreative && !legacyUI)
    {
        int j1 = 0x80ff20;
        std::string s = std::to_string(mc->thePlayer->playerLevel);
        int xpAlpha = hudAlphaByte << 24;
        // FontRenderer honours the colour's alpha byte only when blending is
        // enabled; the item pass leaves blending on, so set it explicitly.
        glEnable(3042);
        glBlendFunc(770, 771);
        if (consoleUI)
        {
            // Console: level top = hotbarTop - (canHurtPlayer ? 18 : 13)
            // in GUI units, centred on the bar and drawn at the plain
            // font size, exactly as Java draws it.
            const bool canHurtPlayer = mc->playerController->shouldDrawHUD();
            const int levelX = (k - fontrenderer->getStringWidth(s)) / 2;
            const int levelY = hotbarTop - (canHurtPlayer ? 18 : 13);
            fontrenderer->drawString(s, levelX + 1, levelY, xpAlpha);
            fontrenderer->drawString(s, levelX - 1, levelY, xpAlpha);
            fontrenderer->drawString(s, levelX, levelY + 1, xpAlpha);
            fontrenderer->drawString(s, levelX, levelY - 1, xpAlpha);
            fontrenderer->drawString(s, levelX, levelY, j1 | xpAlpha);
        }
        else
        {
            int k3 = (k - fontrenderer->getStringWidth(s)) / 2;
            int l3 = (l - hudShift) - 31 - 4;
            fontrenderer->drawString(s, k3 + 1, l3, xpAlpha);
            fontrenderer->drawString(s, k3 - 1, l3, xpAlpha);
            fontrenderer->drawString(s, k3, l3 + 1, xpAlpha);
            fontrenderer->drawString(s, k3, l3 - 1, xpAlpha);
            fontrenderer->drawString(s, k3, l3, j1 | xpAlpha);
        }
        glDisable(3042);
    }

    // Render the character preview (sneak/sprint/fly).
    renderAnimatedCharacter(k, l, f);

    // Debug info
    if (mc->gameSettings->showDebugInfo)
    {
        renderDebugInfo(k, l);
    }

    // Record playing message
    if (recordPlayingUpFor > 0)
    {
        float f2 = static_cast<float>(recordPlayingUpFor) - f;
        int k1 = static_cast<int>((f2 * 256.0f) / 20.0f);
        if (k1 > 255) k1 = 255;
        if (k1 > 0)
        {
            glEnable(3042);
            glBlendFunc(770, 771);
            int k2 = 0xffffff;
            if (recordIsPlaying)
            {
                k2 = hsbToRgb(f2 / 50.0f, 0.7f, 0.6f) & 0xffffff;
            }
            if (consoleUI)
            {
                // Console draws the now-playing line at the same 2/3 scale as
                // the selected-item hint and anchors it one line above the hint's survival/creative position.
                const bool canHurtPlayer = mc->playerController->shouldDrawHUD();
                const int hintY = hotbarTop - (canHurtPlayer ? 57 : 41);
                const float textWidth = static_cast<float>(fontrenderer->getStringWidth(recordPlaying)) * consoleHudTextScale;
                const float textX = (static_cast<float>(k) - textWidth) * 0.5f;
                drawConsoleHudString(fontrenderer, recordPlaying, textX, static_cast<float>(hintY - 8), k2 + (k1 << 24));
            }
            else
            {
                glPushMatrix();
                glTranslatef(static_cast<float>(k / 2), static_cast<float>(l - 48), 0.0f);
                fontrenderer->drawString(recordPlaying,
                    -fontrenderer->getStringWidth(recordPlaying) / 2, -4,
                    k2 + (k1 << 24));
                glPopMatrix();
            }
            glDisable(3042);
        }
    }

    // Held item tooltip
    if (mc->gameSettings->heldItemTooltips && mc->gameSettings->hints)
    {
        if (remainingHighlightTicks > 0 && highlightingItemStack != nullptr && highlightStackIsLive())
        {
            std::string itemName = highlightingItemStack->getDisplayName();
            const bool canHurtPlayer = mc->playerController->shouldDrawHUD();
            const float nameScale = consoleUI ? consoleHudTextScale : 1.0f;
            const int nameWidth = static_cast<int>(static_cast<float>(fontrenderer->getStringWidth(itemName)) * nameScale + 0.5f);
            int tx = (k - nameWidth) / 2;
            int ty;
            if (pocketUI)
            {
                ty = canHurtPlayer ? (l - hudShift) - 55 : (l - hudShift) - 41;
            }
            else if (consoleUI)
            {
                ty = hotbarTop - (canHurtPlayer ? 57 : 41);
            }
            else
            {
                ty = (l - hudShift) - 59;
                if (!canHurtPlayer)
                {
                    ty += 14;
                }
            }

            // Java: "40 ticks with a 10-tick fade.
            // Console: shows the selected-item name for 3 s and fades it out in the last 1 s;
            // Pocket: one second total, full alpha for 0.75 s, then a smooth 0.25 s fade-out.
            int alphaI;
            if (pocketUI)
            {
                if (remainingHighlightTicks >= 5)
                {
                    alphaI = 255;
                }
                else
                {
                    const float t = static_cast<float>(std::max(0, remainingHighlightTicks)) / 5.0f;
                    alphaI = static_cast<int>(t * t * (3.0f - 2.0f * t) * 255.0f);
                }
            }
            else
            {
                const int nameDenom = consoleUI ? 20 : 10;
                alphaI = static_cast<int>(static_cast<float>(remainingHighlightTicks) * 256.0f / static_cast<float>(nameDenom));
                if (alphaI > 255)
                {
                    alphaI = 255;
                }
            }

            alphaI = static_cast<int>(static_cast<float>(alphaI) * hudAlpha);

            if (alphaI > 0)
            {
                // See hudAlphaByte: never hand FontRenderer an alpha byte of
                // 1-3, it would force the text fully opaque.
                alphaI = std::max(4, alphaI);
                glPushMatrix();
                glEnable(3042);
                glBlendFunc(770, 771);
                if (consoleUI)
                {
                    drawConsoleHudString(fontrenderer, itemName, static_cast<float>(tx), static_cast<float>(ty), 0xFFFFFF | (alphaI << 24));
                }
                else
                {
                    fontrenderer->drawStringWithShadow(itemName, tx, ty, 0xFFFFFF | (alphaI << 24));
                }
                glDisable(3042);
                glPopMatrix();
            }
        }
    }

    glEnable(3042);
    glBlendFunc(770, 771);
    glDisable(3008);
    glPushMatrix();
    if (consoleUI)
    {
        // Console anchors the newest chat line at the bottom and older lines stack upward,
        // like Java chat. drawChat already stacks upward from y=0, so the
        // panel just needs a fixed bottom anchor.
        glTranslatef(0.0f, static_cast<float>(l) * 472.0f / 720.0f + 2.0f, 0.0f);
    }
    else if (pocketUI)
    {
        // No bottom anchor is applied here.
    }
    else
    {
        glTranslatef(0.0f, static_cast<float>(l - 48), 0.0f);
    }
    drawChat(updateCounter);
    glPopMatrix();

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(2896);
    glEnable(3008);
}

void GuiIngame::renderBossHealth()
{
    EntityLiving* boss = nullptr;
    const char* bossNameKey = nullptr;
    if (RenderDragon::entityDragon != nullptr)
    {
        boss = RenderDragon::entityDragon;
        RenderDragon::entityDragon = nullptr;
        bossNameKey = "entity.EnderDragon.name";
    }
    else if (RenderGiantZombie::entityGiant != nullptr)
    {
        boss = RenderGiantZombie::entityGiant;
        RenderGiantZombie::entityGiant = nullptr;
        bossNameKey = "entity.Giant.name";
    }
    if (boss == nullptr)
    {
        return;
    }
    const int bossHealth = dynamic_cast<EntityDragon*>(boss) != nullptr ? static_cast<EntityDragon*>(boss)->func_41010_ax() : boss->getEntityHealth();
    const int bossMaxHealth = boss->getMaxHealth();
    FontRenderer* fontrenderer = mc->fontRenderer;
    ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    const int i = scaledresolution.getScaledWidth();
    const int l = scaledresolution.getScaledHeight();
    const bool consoleUI = mc->gameSettings->uiTheme == 1;

    // The translated entity name is the boss's label on the bar.
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    const std::string s = bossMaxHealth > 0 ? stringtranslate->translateKey(bossNameKey) : std::string();

    if (consoleUI)
    {
        const int barW = 182;
        const int barH = 5;
        const int barX = i / 2 - barW / 2;
        const int barY = (l * 72) / 720;
        const float sceneScale = static_cast<float>(l) / 720.0f;
        const float labelCellHeight = 36.0f * sceneScale;
        const float labelTextHeight = 8.0f * consoleHudTextScale;
        const float labelY = static_cast<float>(barY) - labelCellHeight + (labelCellHeight - labelTextHeight) * 0.5f;
        const int fillW = bossMaxHealth > 0 ? static_cast<int>((static_cast<float>(bossHealth) / static_cast<float>(bossMaxHealth)) * static_cast<float>(barW + 1)) : 0;
        drawTexturedModalRect(barX, barY, 0, 74, barW, barH);
        if (fillW > 0)
        {
            drawTexturedModalRect(barX, barY, 0, 79, (std::min)(fillW, barW), barH);
        }

        if (hudAlpha > 0.0f)
        {
            const int labelAlpha = std::max(4, static_cast<int>(0.8f * hudAlpha * 255.0f));
            const int labelColor = (0xffeb0feb & 0x00ffffff) | (labelAlpha << 24);
            const int labelWidth = static_cast<int>(static_cast<float>(fontrenderer->getStringWidth(s)) * consoleHudTextScale + 0.5f);
            drawConsoleHudString(fontrenderer, s, static_cast<float>(i / 2 - labelWidth / 2), labelY, labelColor);
        }
    }
    else
    {
        const int c = 182; // Java: char c = '\266' (octal 266 = 182)
        const int j = i / 2 - c / 2;
        const int k = bossMaxHealth > 0 ? static_cast<int>((static_cast<float>(bossHealth) / static_cast<float>(bossMaxHealth)) * static_cast<float>(c + 1)) : 0;
        const int byte0 = 12;
        drawTexturedModalRect(j, byte0, 0, 74, c, 5);
        drawTexturedModalRect(j, byte0, 0, 74, c, 5);
        if (k > 0)
        {
            drawTexturedModalRect(j, byte0, 0, 79, k, 5);
        }
        fontrenderer->drawStringWithShadow(s, i / 2 - fontrenderer->getStringWidth(s) / 2, byte0 - 10, 0xff00ff);
    }
    glColor4f(1.0f, 1.0f, 1.0f, hudAlpha);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/icons.png"));
}

void GuiIngame::renderAnimatedCharacter(int k, int l, float partialTicks)
{
    (void)k;
    (void)l;
    (void)partialTicks;
    EntityPlayer* player = mc->thePlayer;
    if (player == nullptr || !mc->gameSettings->animatedCharacter)
    {
        animatedCharacterTimer = 0;
        return;
    }

    // Show the animated player model while the player is sneaking, sprinting or flying,
    // and keep it on screen for a short linger once they stop.
    const bool sneaking = player->isSneaking();
    const bool sprinting = player->isSprinting();
    const bool flying = player->capabilities != nullptr && player->capabilities->isFlying;
    if (sneaking || sprinting)
    {
        animatedCharacterTimer = 30;
    }
    else if (flying)
    {
        animatedCharacterTimer = 5;
    }
    else if (animatedCharacterTimer > 0)
    {
        animatedCharacterTimer--;
    }

    if (!(sneaking || sprinting || flying || animatedCharacterTimer > 0))
    {
        return;
    }
    if (hudAlpha <= 0.0f)
    {
        return;
    }

    RenderManager* renderManager = RenderManager::getInstance();
    renderManager->cacheActiveRenderInfo(mc->theWorld, mc->renderEngine, mc->fontRenderer, player, mc->gameSettings, partialTicks);

    RenderHelper::beginHudAlphaBlend(hudAlpha);

    glEnable(32826);
    glEnable(2903);
    glPushMatrix();

    const float pocketDrop = (mc->gameSettings->uiTheme == 2) ? 20.0f : 0.0f;
    glTranslatef(29.0f, 39.0f + pocketDrop, 50.0f);
    const float scale = 12.0f;
    glScalef(-scale, scale, scale);
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);

    const float savedRenderYawOffset = player->renderYawOffset;
    const float savedRotationYaw = player->rotationYaw;
    const float savedRotationPitch = player->rotationPitch;

    const float xd = -40.0f;
    const float yd = 10.0f;
    const float bodyRot = savedRenderYawOffset;

    glRotatef(135.0f, 0.0f, 1.0f, 0.0f);
    RenderHelper::enableStandardItemLighting(mc->gameSettings->entityShading);
    glRotatef(-135.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(-static_cast<float>(atan(yd / 40.0)) * 20.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(bodyRot - static_cast<float>(atan(xd / 40.0)) * 20.0f, 0.0f, 1.0f, 0.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, 240.0f, 240.0f);

    // TU0 - TU11 locks the head to the body so the model faces a fixed forward direction.
    player->renderYawOffset = bodyRot;
    player->rotationYaw = bodyRot;
    player->rotationPitch = -static_cast<float>(atan(yd / 40.0)) * 20.0f;

    glTranslatef(0.0f, static_cast<float>(player->yOffset), 0.0f);
    renderManager->playerViewY = 180.0f;
    renderManager->guiRender = true;
    renderManager->renderEntityWithPosYaw(player, 0.0, 0.0, 0.0, 0.0f, 1.0f);
    renderManager->guiRender = false;

    player->renderYawOffset = savedRenderYawOffset;
    player->rotationYaw = savedRotationYaw;
    player->rotationPitch = savedRotationPitch;

    glPopMatrix();
    RenderHelper::disableStandardItemLighting();
    glDisable(2903);
    glDisable(32826);
    RenderHelper::endHudAlphaBlend();

    OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapEnabled);
    glDisable(3553);
    OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapDisabled);
    glEnable(3553);
    mc->renderEngine->resetBoundTexture();
    glDepthMask(true);
    glDepthFunc(515);
    glEnable(2929);
    glEnable(3008);
    glDisable(3042);
    glBlendFunc(770, 771);
    glShadeModel(7425);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void GuiIngame::renderDebugInfo(int k, int l)
{
    (void)l;
    glPushMatrix();
    // Java translates by (0, 32) only when Minecraft.hasPaidCheckTime > 0;
    // the hasPaidCheck thread is not ported (always 0), so no translate.
    FontRenderer* fontrenderer = mc->fontRenderer;
    const std::string versionLine = std::string("Revision11 ") + client::Minecraft::VERSION + " (" + mc->debug + ")"; // Minecraft 1.1
    fontrenderer->drawStringWithShadow(versionLine, 2, 2, 0xffffff);
    fontrenderer->drawStringWithShadow(mc->debugInfoRenders(), 2, 12, 0xffffff);
    fontrenderer->drawStringWithShadow(mc->func_6262_n(), 2, 22, 0xffffff);
    fontrenderer->drawStringWithShadow(mc->debugInfoEntities(), 2, 32, 0xffffff);
    fontrenderer->drawStringWithShadow(mc->func_21002_o(), 2, 42, 0xffffff);

    std::uint64_t maxMemory = 0;
    std::uint64_t totalMemory = 0;
    std::uint64_t freeMemory = 0;
    getProcessMemory(maxMemory, totalMemory, freeMemory);
    const std::uint64_t usedMemory = totalMemory - freeMemory;
    char buf[128];
    std::snprintf(buf, sizeof(buf), "Used memory: %llu%% (%lluMB) of %lluMB", static_cast<unsigned long long>((usedMemory * 100ULL) / maxMemory), static_cast<unsigned long long>(usedMemory / 1024ULL / 1024ULL), static_cast<unsigned long long>(maxMemory / 1024ULL / 1024ULL));
    std::string s1 = buf;
    drawString(fontrenderer, s1, k - fontrenderer->getStringWidth(s1) - 2, 2, 0xe0e0e0);
    std::snprintf(buf, sizeof(buf), "Allocated memory: %llu%% (%lluMB)", static_cast<unsigned long long>((totalMemory * 100ULL) / maxMemory), static_cast<unsigned long long>(totalMemory / 1024ULL / 1024ULL));
    s1 = buf;
    drawString(fontrenderer, s1, k - fontrenderer->getStringWidth(s1) - 2, 12, 0xe0e0e0);

    if (mc->thePlayer != nullptr)
    {
        std::snprintf(buf, sizeof(buf), "x: %g", mc->thePlayer->posX);
        drawString(fontrenderer, buf, 2, 64, 0xe0e0e0);
        std::snprintf(buf, sizeof(buf), "y: %g", mc->thePlayer->posY);
        drawString(fontrenderer, buf, 2, 72, 0xe0e0e0);
        std::snprintf(buf, sizeof(buf), "z: %g", mc->thePlayer->posZ);
        drawString(fontrenderer, buf, 2, 80, 0xe0e0e0);
        const int facing = util::MathHelper::floor_double(static_cast<double>((mc->thePlayer->rotationYaw * 4.0f) / 360.0f) + 0.5) & 3;
        std::snprintf(buf, sizeof(buf), "f: %d", facing);
        drawString(fontrenderer, buf, 2, 88, 0xe0e0e0);
    }
    if (mc->theWorld != nullptr)
    {
        std::snprintf(buf, sizeof(buf), "Seed: %lld", static_cast<long long>(mc->theWorld->getWorldSeed()));
        drawString(fontrenderer, buf, 2, 104, 0xe0e0e0);
    }
    glPopMatrix();
}

void GuiIngame::updateTick()
{
    if (recordPlayingUpFor > 0)
    {
        recordPlayingUpFor--;
    }
    updateCounter++;

    // Age the selection pulse before the swap check so a freshly selected
    // slot renders at a full 100% on its first frame.
    if (hudOpacityTimer > 0)
    {
        hudOpacityTimer--;
    }

    const bool touchscreen = mc->gameSettings != nullptr && mc->gameSettings->touchscreen;
    const int hotbarSequence = touchscreen ? mc->touchControls.hotbarSelectionSequence() : 0;
    const bool hotbarReselected = touchscreen && hotbarSequence != lastHotbarSelectionSequence;
    lastHotbarSelectionSequence = hotbarSequence;

    if (mc->thePlayer != nullptr)
    {
        // A hotbar scroll pulses the HUD even when the slot being selected is empty.
        const int selectedSlot = mc->thePlayer->inventory->currentItem;
        if (lastSelectedSlot >= 0 && selectedSlot != lastSelectedSlot)
        {
            hudOpacityTimer = 120;
        }
        lastSelectedSlot = selectedSlot;

        ItemStack* var1 = mc->thePlayer->inventory->getCurrentItem();

        if (var1 == nullptr)
        {
            remainingHighlightTicks = 0;
        }
        else if (hotbarReselected)
        {
            // Pocket resets the name time on every hotbar click, even
            // when the active slot was already selected, so the hint returns.
            const bool consoleUI = mc->gameSettings->uiTheme == 1;
            const bool pocketUI = mc->gameSettings->uiTheme == 2;
            remainingHighlightTicks = pocketUI ? 20 : (consoleUI ? 60 : 40);
        }
        else if (highlightingItemStack != nullptr && highlightStackIsLive() && var1->itemID == highlightingItemStack->itemID
            && ItemStack::areItemStackTagsEqual(var1, highlightingItemStack)
            && (var1->isItemStackDamageable() || var1->getItemDamage() == highlightingItemStack->getItemDamage()))
        {
            if (remainingHighlightTicks > 0)
            {
                remainingHighlightTicks--;
            }
        }
        else
        {
            // Java: uses 40 ticks.
            // Console: shows the selected-item name for 3 s (60 ticks).
            // Pocket: uses 20 ticks.
            // Selecting a slot also starts the 6s HUD-opacity pulse.
            const bool consoleUI = mc->gameSettings->uiTheme == 1;
            const bool pocketUI = mc->gameSettings->uiTheme == 2;
            remainingHighlightTicks = pocketUI ? 20 : (consoleUI ? 60 : 40);
            hudOpacityTimer = 120;
        }

        highlightingItemStack = var1;
    }
    else
    {
        // Re-joining a world must not count as a slot change and fire a
        // spurious pulse on the first HUD frame.
        lastSelectedSlot = -1;
    }

    // Java does NOT age chat lines here: ChatLine.updateCounterCreated is the
    // GuiIngame tick stamp captured once at creation, and drawChat fades on
    // (now - created). Incrementing per-line counters kept that delta
    // constant, so messages never faded until refreshChat re-stamped them.
}

void GuiIngame::forgetItemStack(ItemStack* stack)
{
    if (stack != nullptr && highlightingItemStack == stack)
    {
        highlightingItemStack = nullptr;
        remainingHighlightTicks = 0;
    }
}

bool GuiIngame::highlightStackIsLive() const
{
    if (highlightingItemStack == nullptr || mc == nullptr || mc->thePlayer == nullptr || mc->thePlayer->inventory == nullptr)
    {
        return false;
    }
    InventoryPlayer* inventory = mc->thePlayer->inventory;
    for (int i = 0; i < 36; i++)
    {
        if (inventory->mainInventory[i] == highlightingItemStack)
        {
            return true;
        }
    }
    for (int i = 0; i < 4; i++)
    {
        if (inventory->armorInventory[i] == highlightingItemStack)
        {
            return true;
        }
    }
    return inventory->getItemStack() == highlightingItemStack;
}

void GuiIngame::clearChatMessages()
{
    for (ChatLine* line : chatMessageList)
    {
        delete line;
    }
    chatMessageList.clear();
    // Java GuiNewChat.clearChatMessages clears the wrapped list, the
    // un-wrapped chatLines history AND sentMessages; leaving chatLines
    // populated made old messages resurrect on the next refreshChat().
    for (ChatLine* line : chatLines)
    {
        delete line;
    }
    chatLines.clear();
    sentMessages.clear();
}

void GuiIngame::addChatMessage(const std::string& s)
{
    // Java GuiNewChat.func_96129_a: wrap to the chat width, insert each line
    // at the front of the display list, trim to 100, and keep the un-wrapped
    // original in chatLines so refreshChat can re-wrap after settings change.
    // Console caps the chat history at 10 instead.
    const int historyCap = (mc->gameSettings->uiTheme == 1) ? 10 : 100;
    const bool chatOpen = getChatOpen();
    const int width = getChatWidth();
    bool first = true;

    std::vector<std::string> lines = mc->fontRenderer->listFormattedStringToWidth(s, width);
    for (const std::string& line : lines)
    {
        std::string text = line;
        if (chatOpen && scrollOffset > 0)
        {
            isScrolled = true;
            scroll(1);
        }
        if (!first)
        {
            text = " " + text;
        }
        first = false;
        chatMessageList.insert(chatMessageList.begin(), new ChatLine(getUpdateCounter(), text, 0));
    }

    while (chatMessageList.size() > static_cast<std::size_t>(historyCap))
    {
        delete chatMessageList.back();
        chatMessageList.pop_back();
    }

    chatLines.insert(chatLines.begin(), new ChatLine(getUpdateCounter(), trimString(s), 0));
    while (chatLines.size() > static_cast<std::size_t>(historyCap))
    {
        delete chatLines.back();
        chatLines.pop_back();
    }
}

void GuiIngame::addChatMessageTranslate(const std::string& s)
{
    addChatMessage(StringTranslate::getInstance()->translateKey(s));
}

void GuiIngame::renderTouchControls(int k, int l)
{
    if (mc->currentScreen != nullptr || mc->thePlayer == nullptr)
    {
        return;
    }

    TouchControls& touch = mc->touchControls;
    touch.layout(*mc, k, l);

    glEnable(3042);
    glDisable(2929);
    glDisable(3008);
    glBlendFunc(770, 771);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/gui2.png"));

    const float touchAlpha = std::max(0.0f, std::min(1.0f, hudAlpha));
    constexpr float buttonAlpha = 0.49804f;
    constexpr float pauseAlpha = 80.0f / 255.0f;
    constexpr float pressedComponent = 0.75294f;
    constexpr float discreetAlpha = buttonAlpha * 0.25f;
    auto drawPad = [&](TouchControls::PadButton button, int u, int v, bool dim)
    {
        const TouchRect& rect = touch.getPadRect(button);
        if (dim)
        {
            glColor4f(1.0f, 1.0f, 1.0f, touchAlpha * discreetAlpha);
        }
        else if (touch.isPadPressed(button))
        {
            glColor4f(pressedComponent, pressedComponent, pressedComponent, touchAlpha * buttonAlpha);
        }
        else
        {
            glColor4f(1.0f, 1.0f, 1.0f, touchAlpha * buttonAlpha);
        }
        drawTexturedModalRect(rect.x, rect.y, u, v, rect.width, rect.height, 26, 26);
    };

    const bool flying = mc->thePlayer->capabilities != nullptr && mc->thePlayer->capabilities->isFlying;
    const bool changingFlightHeight = touch.isChangingFlightHeight();
    const bool centerFlightHeight = touch.isJumpAtCenter() && changingFlightHeight;
    const bool northDiagonals = !centerFlightHeight && (touch.isNorthJump() || touch.isForwardLatched());

    // Use Controller hides the movement pad and its hit areas.
    if (touch.isDpadVisible())
    {
        const bool dimPadSides = northDiagonals || centerFlightHeight;
        drawPad(TouchControls::PadButton::Left, 26, 107, dimPadSides);
        drawPad(TouchControls::PadButton::Right, 78, 107, dimPadSides);
        drawPad(TouchControls::PadButton::Forward, centerFlightHeight ? 52 : 0, centerFlightHeight ? 133 : 107, false);
        if (northDiagonals)
        {
            // The forward-left/forward-right cells that indicate dynamic strafe.
            drawPad(TouchControls::PadButton::UpLeft, 0, 133, false);
            drawPad(TouchControls::PadButton::UpRight, 26, 133, false);
        }
        drawPad(TouchControls::PadButton::Back, centerFlightHeight ? 78 : 52, centerFlightHeight ? 133 : 107, northDiagonals);
    }
    if (touch.isJumpAtCenter())
    {
        drawPad(TouchControls::PadButton::Jump, 104, flying ? 133 : 107, flying && northDiagonals);
    }
    else if (!mc->isControllerActive())
    {
        // Jump is the standalone right-hand control in the standard layout.
        // A controller hides this right-hand cell too: the whole touch
        // movement cluster is inactive in controller mode.
        const TouchRect& jump = touch.getJumpRect();
        if (touch.isJumpButtonDown())
        {
            glColor4f(pressedComponent, pressedComponent, pressedComponent, touchAlpha * buttonAlpha);
        }
        else
        {
            glColor4f(1.0f, 1.0f, 1.0f, touchAlpha * buttonAlpha);
        }
        drawTexturedModalRect(jump.x, jump.y, 104, flying ? 133 : 107, jump.width, jump.height, 26, 26);
        if (flying)
        {
            const TouchRect& up = touch.getFlyUpRect();
            const TouchRect& down = touch.getFlyDownRect();
            glColor4f(1.0f, 1.0f, 1.0f, touchAlpha * buttonAlpha);
            if (touch.isFlyUpHeld())
            {
                glColor4f(pressedComponent, pressedComponent, pressedComponent, touchAlpha * buttonAlpha);
            }
            drawTexturedModalRect(up.x, up.y, 52, 133, up.width, up.height, 26, 26);
            glColor4f(1.0f, 1.0f, 1.0f, touchAlpha * buttonAlpha);
            if (touch.isFlyDownHeld())
            {
                glColor4f(pressedComponent, pressedComponent, pressedComponent, touchAlpha * buttonAlpha);
            }
            drawTexturedModalRect(down.x, down.y, 78, 133, down.width, down.height, 26, 26);
        }
    }

    const TouchRect& sneak = touch.getSneakRect();
    const bool sneaking = touch.isSneakActive() && mc->thePlayer->isSneaking();
    const int sneakRenderWidth = std::max(1, (sneak.width * 18 + 13) / 26);
    const int sneakRenderHeight = std::max(1, (sneak.height * 18 + 13) / 26);
    const int sneakX = sneak.x + (sneak.width - sneakRenderWidth) / 2;
    const int sneakY = sneak.y + (sneak.height - sneakRenderHeight) / 2;
    if (sneaking)
    {
        glColor4f(pressedComponent, pressedComponent, pressedComponent, touchAlpha * buttonAlpha);
    }
    else
    {
        glColor4f(1.0f, 1.0f, 1.0f, touchAlpha * buttonAlpha);
    }
    if (sneak.width > 0 && sneak.height > 0)
    {
        drawTexturedModalRect(sneakX, sneakY, 218, sneaking ? 64 : 82, sneakRenderWidth, sneakRenderHeight, 18, 18);
    }

    const TouchRect& chat = touch.getChatRect();
    glColor4f(1.0f, 1.0f, 1.0f, touchAlpha * buttonAlpha);
    drawTexturedModalRect(chat.x, chat.y, 200, 82, chat.width, chat.height, 18, 18);
    const TouchRect& pause = touch.getPauseRect();
    glColor4f(1.0f, 1.0f, 1.0f, touchAlpha * pauseAlpha);
    drawTexturedModalRect(pause.x, pause.y, 200, 64, pause.width, pause.height, 18, 18);

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(3008);
    glEnable(2929);
    renderTouchFeedback(k, l);
}

TouchFeedbackRingGeometry computeTouchFeedbackRingGeometry(int pointerX, int pointerY, int viewportWidth, int viewportHeight)
{
    constexpr float PreferredRadius = 40.0f;
    constexpr float EdgeMargin = 2.0f;
    const float halfWidth = std::max(0.0f, static_cast<float>(viewportWidth) * 0.5f - EdgeMargin);
    const float halfHeight = std::max(0.0f, static_cast<float>(viewportHeight) * 0.5f - EdgeMargin);
    const float radius = std::min(PreferredRadius, std::min(halfWidth, halfHeight));

    TouchFeedbackRingGeometry geometry;
    geometry.outerRadius = radius;
    geometry.innerEdge = radius * 0.95f;
    const float minCenterX = EdgeMargin + radius;
    const float maxCenterX = static_cast<float>(viewportWidth) - EdgeMargin - radius;
    const float minCenterY = EdgeMargin + radius;
    const float maxCenterY = static_cast<float>(viewportHeight) - EdgeMargin - radius;
    geometry.centerX = std::clamp(static_cast<float>(pointerX), minCenterX, std::max(minCenterX, maxCenterX));
    geometry.centerY = std::clamp(static_cast<float>(pointerY), minCenterY, std::max(minCenterY, maxCenterY));
    return geometry;
}

void GuiIngame::renderTouchFeedback(int scaledWidth, int scaledHeight)
{
    if (mc->useSplitControls())
    {
        return;
    }
    if (!mc->touchControls.hasLookPosition() || mc->thePlayer == nullptr ||
        mc->thePlayer->inventory == nullptr)
    {
        return;
    }

    // Pocket shows the crosshair instead of the ring while a bow is selected,
    // whether or not it is currently being drawn.
    ItemStack* currentItem = mc->thePlayer->inventory->getCurrentItem();
    if (currentItem != nullptr && currentItem->getItem() == Item::bow)
    {
        return;
    }

    if (mc->touchControls.hasPointer() && !mc->touchControls.feedbackAllowed(*mc))
    {
        return;
    }

    const float feedback = mc->feedbackAlpha;
    const float progress = std::max(0.0f, std::min(1.0f, damageGuiPartialTime));
    if (feedback <= 0.0f && progress <= 0.0f)
    {
        return;
    }
    const float intensity = feedback > 1.0f ? 1.0f : (feedback > 0.0f ? feedback : 0.0f);
    const bool hasTarget = mc->objectMouseOver != nullptr && (mc->objectMouseOver->typeOfHit == util::MovingObjectType::Tile || mc->objectMouseOver->typeOfHit == util::MovingObjectType::Entity);
    const float idleAlpha = hasTarget ? intensity * 0.8f : std::min(intensity * 0.4f, 0.4f);
    const float ringAlpha = progress > 0.0f ? intensity * 0.8f : idleAlpha;

    const TouchControls& touch = mc->touchControls;
    const TouchFeedbackRingGeometry ring = computeTouchFeedbackRingGeometry(touch.lookPointerX(), touch.lookPointerY(), scaledWidth, scaledHeight);
    const float outerRadius = ring.outerRadius;
    const float innerEdge = ring.innerEdge;
    const float centerX = ring.centerX;
    const float centerY = ring.centerY;

    glDisable(3553);
    glEnable(3042);
    glDisable(2929);
    glDisable(2884);
    glDisable(3008);
    glBlendFunc(770, 771);

    Tessellator& tessellator = Tessellator::instance;
    const int segments = 24;
    if (ringAlpha > 0.0f)
    {
        tessellator.startDrawingQuads();
        tessellator.setColorRGBA_F(1.0f, 1.0f, 1.0f, ringAlpha);
        for (int i = 0; i < segments; i++)
        {
            const float a0 = static_cast<float>(i) * 6.2831853f / static_cast<float>(segments);
            const float a1 = static_cast<float>(i + 1) * 6.2831853f / static_cast<float>(segments);
            const float c0 = std::cos(a0);
            const float s0 = std::sin(a0);
            const float c1 = std::cos(a1);
            const float s1 = std::sin(a1);
            tessellator.addVertex(static_cast<double>(centerX) + c0 * outerRadius, static_cast<double>(centerY) + s0 * outerRadius, 0.0);
            tessellator.addVertex(static_cast<double>(centerX) + c1 * outerRadius, static_cast<double>(centerY) + s1 * outerRadius, 0.0);
            tessellator.addVertex(static_cast<double>(centerX) + c1 * innerEdge, static_cast<double>(centerY) + s1 * innerEdge, 0.0);
            tessellator.addVertex(static_cast<double>(centerX) + c0 * innerEdge, static_cast<double>(centerY) + s0 * innerEdge, 0.0);
        }
        tessellator.draw();
    }

    if (progress > 0.0f)
    {
        // The inner mesh is the 95%-radius fan scaled by 0.5 + progress/2.
        const float innerRadius = innerEdge * (0.5f + progress * 0.5f);
        if (mc->gameSettings->uiTheme == 1)
        {
            glBlendFunc(770, 771);
        }
        else
        {
            glBlendFunc(0x0307, 0x0301);
        }
        tessellator.startDrawing(6);
        tessellator.setColorRGBA_F(1.0f, 1.0f, 1.0f, 1.0f);
        tessellator.addVertex(static_cast<double>(centerX), static_cast<double>(centerY), 0.0);
        for (int i = 0; i <= segments; i++)
        {
            const float angle = static_cast<float>(i) * 6.2831853f / static_cast<float>(segments);
            tessellator.addVertex(static_cast<double>(centerX) + std::cos(angle) * innerRadius, static_cast<double>(centerY) + std::sin(angle) * innerRadius, 0.0);
        }
        tessellator.draw();
    }

    glBlendFunc(770, 771);
    glEnable(3008);
    glEnable(2884);
    glEnable(3553);
    glEnable(2929);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void GuiIngame::renderInventorySlot(int slot, int x, int y, float partialTicks)
{
    ItemStack* itemstack = mc->thePlayer->inventory->mainInventory[slot];
    if (itemstack == nullptr)
    {
        return;
    }
    float f1 = static_cast<float>(itemstack->animationsToGo) - partialTicks;
    if (!mc->gameSettings->itemSwapAnimation)
    {
        f1 = 0.0f;
    }
    if (f1 > 0.0f)
    {
        glPushMatrix();
        float f2 = 1.0f + f1 / 5.0f;
        glTranslatef(static_cast<float>(x + 8), static_cast<float>(y + 12), 0.0f);
        glScalef(1.0f / f2, (f2 + 1.0f) / 2.0f, 1.0f);
        glTranslatef(static_cast<float>(-(x + 8)), static_cast<float>(-(y + 12)), 0.0f);
    }
    // The enchanted-item glint path disables blending; re-enable it each slot
    // so the subsequent icons keep the active hotbar alpha.
    glEnable(3042);
    glBlendFunc(770, 771);
    itemRenderer.renderItemIntoGUI(mc->fontRenderer, mc->renderEngine, itemstack, x, y, true);
    if (f1 > 0.0f)
    {
        glPopMatrix();
    }
    glEnable(3042);
    glBlendFunc(770, 771);
    // Console parity: the creative hotbar does not print stack counts, so
    // suppress them when the console HUD theme is active in creative mode.
    // Pocket draws its own (smaller, top-left) count below instead.
    const bool creative = mc->thePlayer != nullptr && mc->thePlayer->capabilities != nullptr && mc->thePlayer->capabilities->depleteBuckets;
    const bool pocketUI = mc->gameSettings->uiTheme == 2;
    const bool renderCount = !pocketUI && !(mc->gameSettings->uiTheme == 1 && creative);
    itemRenderer.renderItemOverlayIntoGUI(mc->fontRenderer, mc->renderEngine, itemstack, x, y, renderCount);
    if (pocketUI && !creative && itemstack->stackSize > 1)
    {
        // Pocket: the stack count sits at the item's
        // top-left in a half-size font, light grey with a shadow,
        // caps at "99+", and is hidden entirely in creative.
        std::string s = itemstack->stackSize >= 100 ? std::string("99+") : std::to_string(itemstack->stackSize);
        const float countAlpha = itemRenderer.guiAlpha;
        const int countA = (countAlpha <= 0.0f) ? 0 : std::max(4, static_cast<int>(countAlpha * 255.0f));
        if (countA > 0)
        {
            glDisable(2896);
            glDisable(2929);
            glPushMatrix();
            glTranslatef(static_cast<float>(x), static_cast<float>(y), 0.0f);
            glScalef(0.5f, 0.5f, 1.0f);
            mc->fontRenderer->drawStringWithShadow(s, 0, 0, 0xCCCCCC | (countA << 24));
            glPopMatrix();
            glEnable(2896);
            glEnable(2929);
        }
    }
}

void GuiIngame::setRecordPlayingMessage(const std::string& s)
{
    recordPlaying = "Now playing: " + s;
    recordPlayingUpFor = 60;
    recordIsPlaying = true;
}

ChatClickData* GuiIngame::func_73766_a(int par1, int par2)
{
    if (!getChatOpen())
    {
        return nullptr;
    }

    ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    const int l = scaledresolution.getScaledHeight();
    const float var5 = getChatScale();
    int var6 = par1 - 3;
    int var7 = par2 - (l - 40);
    var6 = util::MathHelper::floor_float(static_cast<float>(var6) / var5);
    var7 = util::MathHelper::floor_float(static_cast<float>(var7) / var5);

    if (var6 >= 0 && var7 >= 0)
    {
        const int var8 = (std::min)(getVisibleLineCount(), static_cast<int>(chatMessageList.size()));

        if (var6 <= util::MathHelper::floor_float(static_cast<float>(getChatWidth()) / var5) && var7 < mc->fontRenderer->FONT_HEIGHT * var8 + var8)
        {
            const int var9 = var7 / (mc->fontRenderer->FONT_HEIGHT + 1) + scrollOffset;
            if (var9 < 0 || var9 >= static_cast<int>(chatMessageList.size()))
            {
                return nullptr;
            }
            return new ChatClickData(mc->fontRenderer, chatMessageList[static_cast<std::size_t>(var9)], var6,
                var7 - (var9 - scrollOffset) * mc->fontRenderer->FONT_HEIGHT + var9);
        }
    }

    return nullptr;
}

void GuiIngame::drawChat(int par1)
{
    if (mc->gameSettings->chatVisibility == 2)
    {
        return;
    }

    const bool pocketChat = mc->gameSettings->uiTheme == 2;
    const int var2 = pocketChat ? 10 : getVisibleLineCount();
    const std::size_t var5 = chatMessageList.size();
    if (var5 == 0)
    {
        return;
    }

    bool var3 = false;
    int var4 = 0;
    int var14 = 0;
    const float var6 = mc->gameSettings->chatOpacity * 0.9f + 0.1f;

    if (getChatOpen())
    {
        var3 = true;
    }

    const float var7 = getChatScale();
    const int var8 = ceilingFloatInt(static_cast<float>(getChatWidth()) / var7);

    glPushMatrix();
    // Anchor Minecraft 1.1
    glTranslatef(2.0f, 8.0f, 0.0f);
    glScalef(var7, var7, 1.0f);

    for (int var9 = 0; var9 + scrollOffset < static_cast<int>(var5) && var9 < var2; ++var9)
    {
        ChatLine* var10 = chatMessageList[static_cast<std::size_t>(var9 + scrollOffset)];
        if (var10 == nullptr)
        {
            continue;
        }

        const int var11 = par1 - var10->updateCounter;
        if (var11 < 200 || var3)
        {
            double var12 = static_cast<double>(var11) / 200.0;
            var12 = 1.0 - var12;
            var12 *= 10.0;
            if (var12 < 0.0)
            {
                var12 = 0.0;
            }
            if (var12 > 1.0)
            {
                var12 = 1.0;
            }
            var12 *= var12;
            var14 = static_cast<int>(255.0 * var12);

            if (var3)
            {
                var14 = 255;
            }
            var14 = static_cast<int>(static_cast<float>(var14) * var6);
            ++var4;

            if (var14 > 3)
            {
                const bool consoleChat = mc->gameSettings->uiTheme == 1;
                const int pitch = consoleChat ? 12 : 9;
                const int var15 = consoleChat ? 22 : 0;
                const int var16 = pocketChat ? static_cast<int>(40.0f / var7) + (pitch - 1) + var9 * pitch : -var9 * pitch;
                int bandLeft = var15;
                int bandRight = var15 + var8 + 4;
                if (consoleChat || pocketChat)
                {
                    ScaledResolution chatScaled(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
                    const int fullW = ceilingFloatInt(static_cast<float>(chatScaled.getScaledWidth()) / var7);
                    // Pocket keeps Java's 2-unit left inset (bandLeft 0 lands at
                    // screen x = 2 after the anchor translate); console runs the band flush to the left edge.
                    bandLeft = consoleChat ? -2 : 0;
                    bandRight = fullW - 2;
                }
                drawRect(bandLeft, var16 - pitch, bandRight, var16, var14 / 2 << 24);
                glEnable(3042);
                std::string var17 = var10->message;
                if (!mc->gameSettings->chatColours)
                {
                    var17 = FontRenderer::stripControlCodes(var17);
                }
                if (consoleChat)
                {
                    // Console chat is point size 20, so its glyphs are about 2/3 the
                    // height of the 3x Java font. The selected-item name and the
                    // boss health name use the same helper, which is what keeps
                    // all three labels at one exact size.
                    drawConsoleHudString(mc->fontRenderer, var17, static_cast<float>(var15), static_cast<float>(var16 - pitch + 2), 16777215 + (var14 << 24));
                }
                else
                {
                    mc->fontRenderer->drawStringWithShadow(var17, var15, var16 - pitch + 1, 16777215 + (var14 << 24));
                }
            }
        }
    }

    if (var3)
    {
        const int var9 = (mc->gameSettings->uiTheme == 1) ? 12 : mc->fontRenderer->FONT_HEIGHT;
        glTranslatef(-3.0f, 0.0f, 0.0f);
        const int var18 = static_cast<int>(var5) * var9 + static_cast<int>(var5);
        const int var11 = var4 * var9 + var4;
        const int var19 = scrollOffset * var11 / static_cast<int>(var5);
        const int var13 = var11 * var11 / var18;

        if (var18 != var11)
        {
            var14 = var19 > 0 ? 170 : 96;
            const int var20 = isScrolled ? 13382451 : 3355562;
            drawRect(0, -var19, 2, -var19 - var13, var20 + (var14 << 24));
            drawRect(2, -var19, 1, -var19 - var13, 13421772 + (var14 << 24));
        }
    }

    glPopMatrix();
}

void GuiIngame::refreshChat()
{
    // Java func_96132_b: re-wrap every stored message with the current
    // settings, preserving original timestamps.
    for (ChatLine* line : chatMessageList)
    {
        delete line;
    }
    chatMessageList.clear();
    resetScroll();

    for (std::size_t var1 = chatLines.size(); var1-- > 0;)
    {
        ChatLine* var2 = chatLines[var1];
        const bool chatOpen = getChatOpen();
        bool first = true;
        std::vector<std::string> lines = mc->fontRenderer->listFormattedStringToWidth(var2->message, getChatWidth());
        for (const std::string& line : lines)
        {
            std::string text = line;
            if (chatOpen && scrollOffset > 0)
            {
                isScrolled = true;
                scroll(1);
            }
            if (!first)
            {
                text = " " + text;
            }
            first = false;
            chatMessageList.insert(chatMessageList.begin(), new ChatLine(var2->updateCounter, text, var2->chatLineID));
        }
    }

    // Java caps the wrapped list at 100 inside func_96129_a during the
    // re-wrap; the console theme caps at 10.
    const std::size_t historyCap = (mc->gameSettings->uiTheme == 1) ? 10 : 100;
    while (chatMessageList.size() > historyCap)
    {
        delete chatMessageList.back();
        chatMessageList.pop_back();
    }
}

void GuiIngame::resetScroll()
{
    scrollOffset = 0;
    isScrolled = false;
}

void GuiIngame::scroll(int par1)
{
    scrollOffset += par1;
    const int var2 = static_cast<int>(chatMessageList.size());
    if (scrollOffset > var2 - getVisibleLineCount())
    {
        scrollOffset = var2 - getVisibleLineCount();
    }
    if (scrollOffset <= 0)
    {
        scrollOffset = 0;
        isScrolled = false;
    }
}

void GuiIngame::addToSentMessages(const std::string& par1Str)
{
    if (sentMessages.empty() || sentMessages.back() != par1Str)
    {
        sentMessages.push_back(par1Str);
    }
}

std::vector<std::string>& GuiIngame::getSentMessages()
{
    return sentMessages;
}

int GuiIngame::getSentHistorySize() const
{
    return static_cast<int>(sentMessages.size());
}

int GuiIngame::getUpdateCounter() const
{
    return updateCounter;
}

bool GuiIngame::getChatOpen() const
{
    return mc->currentScreen != nullptr && dynamic_cast<GuiChat*>(mc->currentScreen) != nullptr;
}

int GuiIngame::getChatWidth()
{
    return chatWidthFromSetting(mc->gameSettings->chatWidth);
}

int GuiIngame::getChatHeight()
{
    return chatHeightFromSetting(getChatOpen() ? mc->gameSettings->chatHeightFocused : mc->gameSettings->chatHeightUnfocused);
}

float GuiIngame::getChatScale() const
{
    return mc->gameSettings->chatScale;
}

int GuiIngame::getVisibleLineCount()
{
    if (mc->gameSettings->uiTheme == 1)
    {
        return 10;
    }
    return getChatHeight() / 9;
}

int GuiIngame::chatWidthFromSetting(float par0)
{
    return util::MathHelper::floor_float(par0 * (320.0f - 40.0f) + 40.0f);
}

int GuiIngame::chatHeightFromSetting(float par0)
{
    return util::MathHelper::floor_float(par0 * (180.0f - 20.0f) + 20.0f);
}

void GuiIngame::renderVignette(float playerBrightness, int width, int height)
{
    float f = 1.0f - playerBrightness;
    if (f < 0.0f) f = 0.0f;
    if (f > 1.0f) f = 1.0f;
    prevVignetteBrightness += (f - prevVignetteBrightness) * 0.01f;
    glDisable(2929);
    glDepthMask(false);
    glBlendFunc(0, 769);
    glColor4f(prevVignetteBrightness, prevVignetteBrightness, prevVignetteBrightness, 1.0f);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("%blur%/misc/vignette.png"));
    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV(0.0, static_cast<double>(height), -90.0, 0.0, 1.0);
    tessellator.addVertexWithUV(static_cast<double>(width), static_cast<double>(height), -90.0, 1.0, 1.0);
    tessellator.addVertexWithUV(static_cast<double>(width), 0.0, -90.0, 1.0, 0.0);
    tessellator.addVertexWithUV(0.0, 0.0, -90.0, 0.0, 0.0);
    tessellator.draw();
    glDepthMask(true);
    glEnable(2929);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBlendFunc(770, 771);
}

void GuiIngame::renderPumpkinBlur(int width, int height)
{
    glDisable(2929);
    glDepthMask(false);
    glBlendFunc(770, 771);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(3008);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("%blur%/misc/pumpkinblur.png"));
    Tessellator::instance.startDrawingQuads();
    Tessellator::instance.addVertexWithUV(0.0, static_cast<double>(height), -90.0, 0.0, 1.0);
    Tessellator::instance.addVertexWithUV(static_cast<double>(width), static_cast<double>(height), -90.0, 1.0, 1.0);
    Tessellator::instance.addVertexWithUV(static_cast<double>(width), 0.0, -90.0, 1.0, 0.0);
    Tessellator::instance.addVertexWithUV(0.0, 0.0, -90.0, 0.0, 0.0);
    Tessellator::instance.draw();
    glDepthMask(true);
    glEnable(2929);
    glEnable(3008);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void GuiIngame::renderPortalOverlay(float f, int width, int height)
{
    if (f < 1.0f)
    {
        f = f * f;
        f = f * f;
        f = f * 0.8f + 0.2f;
    }
    glDisable(3008);
    glDisable(2929);
    glDepthMask(false);
    glBlendFunc(770, 771);
    glColor4f(1.0f, 1.0f, 1.0f, f);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/terrain.png"));
    int blockTex = Block::portal->blockIndexInTexture;
    float u1 = static_cast<float>(blockTex % 16) / 16.0f;
    float v1 = static_cast<float>(blockTex / 16) / 16.0f;
    float u2 = static_cast<float>(blockTex % 16 + 1) / 16.0f;
    float v2 = static_cast<float>(blockTex / 16 + 1) / 16.0f;
    Tessellator::instance.startDrawingQuads();
    Tessellator::instance.addVertexWithUV(0.0, static_cast<double>(height), -90.0, u1, v2);
    Tessellator::instance.addVertexWithUV(static_cast<double>(width), static_cast<double>(height), -90.0, u2, v2);
    Tessellator::instance.addVertexWithUV(static_cast<double>(width), 0.0, -90.0, u2, v1);
    Tessellator::instance.addVertexWithUV(0.0, 0.0, -90.0, u1, v1);
    Tessellator::instance.draw();
    glDepthMask(true);
    glEnable(2929);
    glEnable(3008);
}

} // namespace RevisionEngine

