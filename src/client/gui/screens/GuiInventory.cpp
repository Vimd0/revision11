#include "client/gui/screens/GuiInventory.h"

#include "stats/AchievementList.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/EntityLiving.h"
#include "client/gui/FontRenderer.h"
#include "client/gui/screens/GuiContainerCreative.h"
#include "world/entity/player/InventoryPlayer.h"
#include "client/renderer/OpenGlHelper.h"
#include "client/gamemode/PlayerController.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/entity/RenderManager.h"
#include "locale/StatCollector.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "client/GameSettings.h"
#include "platform/GL.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiInventory::GuiInventory(EntityPlayer* entityplayer, bool forceSurvival) : GuiContainer(entityplayer->inventorySlots), player(entityplayer), mouseX_f(0.0f), mouseY_f(0.0f), forceSurvival(forceSurvival)
{
    ownsContainer = false;
    allowUserInput = true;
    entityplayer->triggerAchievement(reinterpret_cast<StatBase*>(AchievementList::openInventory));
}

void GuiInventory::initGui()
{
    if (!forceSurvival && mc->playerController->isInCreativeMode())
    {
        mc->displayGuiScreen(new GuiContainerCreative(mc->thePlayer));
        return;
    }
    GuiContainer::initGui();
    // shift the whole container right to make room for the potion effect panel on the left.
    if (!player->func_40118_aO().empty())
    {
        guiLeft = 160 + (width - xSize - 200) / 2;
    }
}

void GuiInventory::updateScreen()
{
    if (!forceSurvival && mc->playerController->isInCreativeMode())
    {
        mc->displayGuiScreen(new GuiContainerCreative(mc->thePlayer));
    }
}

void GuiInventory::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    mouseX_f = static_cast<float>(mouseX);
    mouseY_f = static_cast<float>(mouseY);
    GuiContainer::drawScreen(mouseX, mouseY, partialTicks);
}

void GuiInventory::drawGuiContainerBackgroundLayer(float, int, int)
{
    int k = mc->renderEngine->getTexture("/gui/inventory.png");
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(k);
    int l = guiLeft;
    int i1 = guiTop;
    drawTexturedModalRect(l, i1, 0, 0, xSize, ySize);
    func_40218_g();

    // Bug in original Java 1.1. The player model rendered at half
    // brightness whenever a potion effect was active. This fixes it.
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    glEnable(32826);
    glEnable(2903);
    glPushMatrix();
    glTranslatef(static_cast<float>(l + 51), static_cast<float>(i1 + 75), 50.0f);
    float f1 = 30.0f;
    glScalef(-f1, f1, f1);
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);

    // Save entity rotation
    float savedRenderYawOffset = player->renderYawOffset;
    float savedRotationYaw = player->rotationYaw;
    float savedRotationPitch = player->rotationPitch;

    // Touch mode has no cursor to track: keep the inventory preview facing
    // straight forward instead of following the last touch position.
    const bool trackCursor = mc != nullptr && (!mc->touchscreenUi() || mc->isControllerPointerActive());
    float f5 = trackCursor ? static_cast<float>(l + 51) - mouseX_f : 0.0f;
    float f6 = trackCursor ? static_cast<float>((i1 + 75) - 50) - mouseY_f : 0.0f;

    glRotatef(135.0f, 0.0f, 1.0f, 0.0f);
    RenderHelper::enableStandardItemLighting(mc->gameSettings->entityShading);
    glRotatef(-135.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(-(static_cast<float>(atan(f6 / 40.0)) * 20.0f), 1.0f, 0.0f, 0.0f);

    // Set entity rotation for preview
    player->renderYawOffset = static_cast<float>(atan(f5 / 40.0)) * 20.0f;
    player->rotationYaw = static_cast<float>(atan(f5 / 40.0)) * 40.0f;
    player->rotationPitch = -(static_cast<float>(atan(f6 / 40.0)) * 20.0f);

    glTranslatef(0.0f, static_cast<float>(player->yOffset), 0.0f);
    RenderManager* renderManager = RenderManager::getInstance();
    renderManager->playerViewY = 180.0f;
    renderManager->guiRender = true;
    renderManager->renderEntityWithPosYaw(player, 0.0, 0.0, 0.0, 0.0f, 1.0f);
    renderManager->guiRender = false;

    // Restore entity rotation
    player->renderYawOffset = savedRenderYawOffset;
    player->rotationYaw = savedRotationYaw;
    player->rotationPitch = savedRotationPitch;

    glPopMatrix();
    RenderHelper::disableStandardItemLighting();
    glDisable(32826);
}

void GuiInventory::drawGuiContainerForegroundLayer(int, int)
{
    fontRenderer->drawString(forceSurvival ? "Inventory" : "Crafting", 86, 16, 0x404040);
}

void GuiInventory::func_40218_g()
{
    // Draw the potion effect panel to the left of the container.
    int i = guiLeft - 124;
    int j = guiTop;
    int k = mc->renderEngine->getTexture("/gui/inventory.png");
    std::vector<PotionEffect*> collection = player->func_40118_aO();
    if (collection.empty())
    {
        return;
    }
    int l = 33;
    if (collection.size() > 5)
    {
        l = 132 / (static_cast<int>(collection.size()) - 1);
    }
    for (PotionEffect* effect : collection)
    {
        Potion* potion = Potion::potionTypes[effect->getPotionID()];
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        mc->renderEngine->bindTexture(k);
        drawTexturedModalRect(i, j, 0, ySize, 140, 32);
        if (potion->hasStatusIcon())
        {
            int i1 = potion->getStatusIconIndex();
            drawTexturedModalRect(i + 6, j + 7, (i1 % 8) * 18, ySize + 32 + (i1 / 8) * 18, 18, 18);
        }
        std::string s = StatCollector::translateToLocal(potion->getName());
        if (effect->getAmplifier() == 1)
        {
            s = s + " II";
        }
        else if (effect->getAmplifier() == 2)
        {
            s = s + " III";
        }
        else if (effect->getAmplifier() == 3)
        {
            s = s + " IV";
        }
        fontRenderer->drawStringWithShadow(s, i + 10 + 18, j + 6, 0xffffff);
        std::string s1 = Potion::func_40620_a(*effect);
        fontRenderer->drawStringWithShadow(s1, i + 10 + 18, j + 6 + 10, 0x7f7f7f);
        j += l;
    }
}

} // namespace RevisionEngine

