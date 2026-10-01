#include "GuiIngame.h"

#include "block/Block.h"
#include "block/BlockPortal.h"
#include "ChatClickData.h"
#include "ChatLine.h"
#include "entity/EntityDragon.h"
#include "entity/EntityPlayer.h"
#include "entity/EntityPlayerSP.h"
#include "renderer/EntityRenderer.h"
#include "renderer/FontRenderer.h"
#include "entity/FoodStats.h"
#include "GuiChat.h"
#include "inventory/InventoryPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "block/Material.h"
#include "entity/PlayerCapabilities.h"
#include "potion/Potion.h"
#include "entity/PlayerController.h"
#include "renderer/RenderEngine.h"
#include "renderer/RenderHelper.h"
#include "renderer/RenderItem.h"
#include "renderer/RenderDragon.h"
#include "renderer/ScaledResolution.h"
#include "common/StringTranslate.h"
#include "renderer/Tessellator.h"
#include "world/World.h"
#include "world/WorldInfo.h"
#include "util/Random.h"

#include "client/Minecraft.h"
#include "platform/GL.h"
#include "util/MathHelper.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <windows.h>
#include <psapi.h>
#pragma comment(lib, "psapi.lib")

namespace RevisionEngine
{

namespace
{

int ceilingFloatInt(float f)
{
    const int i = static_cast<int>(f);
    return f > static_cast<float>(i) ? i + 1 : i;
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
    MEMORYSTATUSEX memoryStatusEx;
    memoryStatusEx.dwLength = sizeof(MEMORYSTATUSEX);
    if (!GlobalMemoryStatusEx(&memoryStatusEx))
    {
        maxMemory = 0;
        totalMemory = 0;
        freeMemory = 0;
        return;
    }
    maxMemory = memoryStatusEx.ullTotalPhys;
    PROCESS_MEMORY_COUNTERS_EX processMemoryCounters;
    processMemoryCounters.cb = sizeof(PROCESS_MEMORY_COUNTERS_EX);
    if (GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&processMemoryCounters), sizeof(PROCESS_MEMORY_COUNTERS_EX)))
    {
        totalMemory = processMemoryCounters.WorkingSetSize;
        const std::uint64_t privateCommit = processMemoryCounters.PrivateUsage;
        freeMemory = totalMemory > privateCommit ? totalMemory - privateCommit : 0;
    }
    else
    {
        totalMemory = memoryStatusEx.ullTotalPhys - memoryStatusEx.ullAvailPhys;
        freeMemory = memoryStatusEx.ullAvailPhys;
    }
}

} // namespace

RenderItem GuiIngame::itemRenderer;

GuiIngame::GuiIngame(client::Minecraft* minecraft) : chatMessageList(), mc(minecraft), updateCounter(0), recordPlaying(""), recordPlayingUpFor(0), recordIsPlaying(false), prevVignetteBrightness(1.0f), remainingHighlightTicks(0), highlightingItemStack(nullptr), damageGuiPartialTime(0.0f), field_933_a(""), sentMessages(), chatLines(), scrollOffset(0), isScrolled(false)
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

    if (RevisionEngine::client::Minecraft::isFancyGraphicsEnabled())
    {
        if (mc->thePlayer != nullptr)
        {
            renderVignette(mc->thePlayer->getEntityBrightness(f), k, l);
        }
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
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/gui.png"));
        InventoryPlayer* inventoryplayer = mc->thePlayer->inventory;
        zLevel = -90.0f;
        // Hotbar background
        drawTexturedModalRect(k / 2 - 91, l - 22, 0, 0, 182, 22);
        // Selected slot highlight
        drawTexturedModalRect((k / 2 - 91 - 1) + inventoryplayer->currentItem * 20, l - 22 - 1, 0, 22, 24, 22);

        // Crosshair from /gui/icons.png
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/icons.png"));
        glEnable(3042);
        glBlendFunc(775, 769);
        drawTexturedModalRect(k / 2 - 7, l / 2 - 7, 0, 0, 16, 16);
        glDisable(3042);

        renderBossHealth();

        // Hotbar icons
        if (mc->playerController->shouldDrawHUD())
        {
            // Hearts
            int health = mc->thePlayer->getEntityHealth();
            int healthPrev = mc->thePlayer->prevHealth;
            int heartsLeft = k / 2 - 91;
            int heartsTop = l - 39;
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
                if (mc->theWorld != nullptr && mc->theWorld->getWorldInfo()->isHardcoreModeEnabled())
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
            int armorTop = l - 39 - 10;  // j9 = k8 - 10
            if (armorValue > 0)
            {
                for (int idx = 0; idx < 10; idx++)
                {
                    int hx = heartsLeft + idx * 8;
                    if (idx * 2 + 1 < armorValue)
                    {
                        drawTexturedModalRect(hx, armorTop, 34, 9, 9, 9);
                    }
                    else if (idx * 2 + 1 == armorValue)
                    {
                        drawTexturedModalRect(hx, armorTop, 25, 9, 9, 9);
                    }
                    else if (idx * 2 + 1 > armorValue)
                    {
                        drawTexturedModalRect(hx, armorTop, 16, 9, 9, 9);
                    }
                }
            }

            // Food bar
            int foodLevel = mc->thePlayer->getFoodStats()->getFoodLevel();
            int foodRight = k / 2 + 91;  // j7 = k / 2 + 91

            for (int idx = 0; idx < 10; idx++)
            {
                int hx = foodRight - idx * 8 - 9;  // l13 = j7 - i11 * 8 - 9

                // Food saturation wobble
                int foodY = heartsTop;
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
                int airY = l - 49;  // Java: j9 = (l-39) - 10 = l - 49
                for (int idx = 0; idx < fullBubbles + totalBubbles; idx++)
                {
                    int ax = k / 2 + 91 - idx * 8 - 9;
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
            if (xpBarCap > 0)
            {
                int xpBarWidth = static_cast<int>(mc->thePlayer->currentXP * static_cast<float>(182 + 1));
                int xpBarY = (l - 32) + 3;  // l9 = (l - 32) + 3 = l - 29
                drawTexturedModalRect(k / 2 - 91, xpBarY, 0, 64, 182, 5);
                if (xpBarWidth > 0)
                {
                    drawTexturedModalRect(k / 2 - 91, xpBarY, 0, 69, xpBarWidth, 5);
                }
            }

            // Restore icons.png for crosshair area
            mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/icons.png"));
        }

        // Hotbar items
        glDisable(3042);
        glEnable(32826);
        RenderHelper::func_41089_c();
        for (int slot = 0; slot < 9; slot++)
        {
            int sx = (k / 2 - 90) + slot * 20 + 2;
            int sy = l - 16 - 3;
            renderInventorySlot(slot, sx, sy, f);
        }
        RenderHelper::disableStandardItemLighting();
        glDisable(32826);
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
    if (mc->thePlayer != nullptr && mc->thePlayer->playerLevel > 0)
    {
        int j1 = 0x80ff20;
        std::string s = std::to_string(mc->thePlayer->playerLevel);
        int k3 = (k - fontrenderer->getStringWidth(s)) / 2;
        int l3 = l - 31 - 4;
        fontrenderer->drawString(s, k3 + 1, l3, 0);
        fontrenderer->drawString(s, k3 - 1, l3, 0);
        fontrenderer->drawString(s, k3, l3 + 1, 0);
        fontrenderer->drawString(s, k3, l3 - 1, 0);
        fontrenderer->drawString(s, k3, l3, j1);
    }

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
            glPushMatrix();
            glTranslatef(static_cast<float>(k / 2), static_cast<float>(l - 48), 0.0f);
            glEnable(3042);
            glBlendFunc(770, 771);
            int k2 = 0xffffff;
            if (recordIsPlaying)
            {
                k2 = hsbToRgb(f2 / 50.0f, 0.7f, 0.6f) & 0xffffff;
            }
            fontrenderer->drawString(recordPlaying,
                -fontrenderer->getStringWidth(recordPlaying) / 2, -4,
                k2 + (k1 << 24));
            glDisable(3042);
            glPopMatrix();
        }
    }

    // Held item tooltip
    if (mc->gameSettings->heldItemTooltips)
    {
        if (remainingHighlightTicks > 0 && highlightingItemStack != nullptr)
        {
            std::string itemName = highlightingItemStack->getDisplayName();
            int tx = (k - fontrenderer->getStringWidth(itemName)) / 2;
            int ty = l - 59;

            // Java 1.5.2 GuiIngame: the held-item name only shifts up when the
            // HUD (hotbar) is not drawn, i.e. in creative.
            if (!mc->playerController->shouldDrawHUD())
            {
                ty += 14;
            }

            int alphaI = static_cast<int>(static_cast<float>(remainingHighlightTicks) * 256.0f / 10.0f);

            if (alphaI > 255)
            {
                alphaI = 255;
            }

            if (alphaI > 0)
            {
                glPushMatrix();
                glEnable(3042);
                glBlendFunc(770, 771);
                fontrenderer->drawStringWithShadow(itemName, tx, ty, 0xFFFFFF + (alphaI << 24));
                glDisable(3042);
                glPopMatrix();
            }
        }
    }

    glEnable(3042);
    glBlendFunc(770, 771);
    glDisable(3008);
    glPushMatrix();
    glTranslatef(0.0f, static_cast<float>(l - 48), 0.0f);
    drawChat(updateCounter);
    glPopMatrix();

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(2896);
    glEnable(3008);
}

// On the screen while the dragon renders. RenderDragon.entityDragon is set by
// the last dragon render each frame and is consumed (nulled) here.
void GuiIngame::renderBossHealth()
{
    if (RenderDragon::entityDragon == nullptr)
    {
        return;
    }
    EntityDragon* entitydragon = RenderDragon::entityDragon;
    RenderDragon::entityDragon = nullptr;
    FontRenderer* fontrenderer = mc->fontRenderer;
    ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    int i = scaledresolution.getScaledWidth();
    int c = 182; // Java: char c = '\266' (octal 266 = 182)
    int j = i / 2 - c / 2;
    int k = (int)(((float)entitydragon->func_41010_ax() / (float)entitydragon->getMaxHealth()) * (float)(c + 1));
    int byte0 = 12;
    drawTexturedModalRect(j, byte0, 0, 74, c, 5);
    drawTexturedModalRect(j, byte0, 0, 74, c, 5);
    if (k > 0)
    {
        drawTexturedModalRect(j, byte0, 0, 79, k, 5);
    }
    const std::string s = "Ender Dragon"; // Boss health
    fontrenderer->drawStringWithShadow(s, i / 2 - fontrenderer->getStringWidth(s) / 2, byte0 - 10, 0xff00ff);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/icons.png"));
}

void GuiIngame::renderDebugInfo(int k, int l)
{
    (void)l;
    glPushMatrix();
    // Java translates by (0, 32) only when Minecraft.hasPaidCheckTime > 0;
    // the hasPaidCheck thread is not ported (always 0), so no translate.
    FontRenderer* fontrenderer = mc->fontRenderer;
    fontrenderer->drawStringWithShadow("Revision11 v1.0.0 (" + mc->debug + ")", 2, 2, 0xffffff); // Minecraft 1.1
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

    if (mc->thePlayer != nullptr)
    {
        ItemStack* var1 = mc->thePlayer->inventory->getCurrentItem();

        if (var1 == nullptr)
        {
            remainingHighlightTicks = 0;
        }
        else if (highlightingItemStack != nullptr && var1->itemID == highlightingItemStack->itemID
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
            remainingHighlightTicks = 40;
        }

        highlightingItemStack = var1;
    }

    // Java does NOT age chat lines here: ChatLine.updateCounterCreated is the
    // GuiIngame tick stamp captured once at creation, and drawChat fades on
    // (now - created). Incrementing per-line counters kept that delta
    // constant, so messages never faded until refreshChat re-stamped them.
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

    while (chatMessageList.size() > 100)
    {
        delete chatMessageList.back();
        chatMessageList.pop_back();
    }

    chatLines.insert(chatLines.begin(), new ChatLine(getUpdateCounter(), trimString(s), 0));
    while (chatLines.size() > 100)
    {
        delete chatLines.back();
        chatLines.pop_back();
    }
}

void GuiIngame::addChatMessageTranslate(const std::string& s)
{
    addChatMessage(StringTranslate::getInstance()->translateKey(s));
}

void GuiIngame::renderInventorySlot(int slot, int x, int y, float partialTicks)
{
    ItemStack* itemstack = mc->thePlayer->inventory->mainInventory[slot];
    if (itemstack == nullptr)
    {
        return;
    }
    float f1 = static_cast<float>(itemstack->animationsToGo) - partialTicks;
    if (f1 > 0.0f)
    {
        glPushMatrix();
        float f2 = 1.0f + f1 / 5.0f;
        glTranslatef(static_cast<float>(x + 8), static_cast<float>(y + 12), 0.0f);
        glScalef(1.0f / f2, (f2 + 1.0f) / 2.0f, 1.0f);
        glTranslatef(static_cast<float>(-(x + 8)), static_cast<float>(-(y + 12)), 0.0f);
    }
    itemRenderer.renderItemIntoGUI(mc->fontRenderer, mc->renderEngine, itemstack, x, y);
    if (f1 > 0.0f)
    {
        glPopMatrix();
    }
    itemRenderer.renderItemOverlayIntoGUI(mc->fontRenderer, mc->renderEngine, itemstack, x, y);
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

    const int var2 = getVisibleLineCount();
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
                const int var15 = 0;
                const int var16 = -var9 * 9;
                drawRect(var15, var16 - 9, var15 + var8 + 4, var16, var14 / 2 << 24);
                glEnable(3042);
                std::string var17 = var10->message;
                if (!mc->gameSettings->chatColours)
                {
                    var17 = FontRenderer::stripControlCodes(var17);
                }
                mc->fontRenderer->drawStringWithShadow(var17, var15, var16 - 8, 16777215 + (var14 << 24));
            }
        }
    }

    if (var3)
    {
        const int var9 = mc->fontRenderer->FONT_HEIGHT;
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
    // re-wrap; do the same so a long history cannot overflow the display cap.
    while (chatMessageList.size() > 100)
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

