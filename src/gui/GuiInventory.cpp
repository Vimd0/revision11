#include "gui/GuiInventory.h"

#include "stats/AchievementList.h"
#include "entity/EntityPlayer.h"
#include "entity/EntityLiving.h"
#include "renderer/FontRenderer.h"
#include "gui/GuiContainerCreative.h"
#include "inventory/InventoryPlayer.h"
#include "renderer/OpenGlHelper.h"
#include "entity/PlayerController.h"
#include "renderer/RenderEngine.h"
#include "renderer/RenderHelper.h"
#include "renderer/RenderManager.h"
#include "common/StatCollector.h"
#include "util/GameSettings.h"
#include "platform/GL.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiInventory::GuiInventory(EntityPlayer* entityplayer) : GuiContainer(entityplayer->inventorySlots), player(entityplayer), mouseX_f(0.0f), mouseY_f(0.0f)
{
    ownsContainer = false;
    allowUserInput = true;
    entityplayer->triggerAchievement(reinterpret_cast<StatBase*>(AchievementList::openInventory));
}

void GuiInventory::initGui()
{
    if (mc->playerController->isInCreativeMode())
    {
        mc->displayGuiScreen(new GuiContainerCreative(mc->thePlayer));
        return;
    }
    GuiContainer::initGui();
}

void GuiInventory::updateScreen()
{
    if (mc->playerController->isInCreativeMode())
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

    // func_40218_g() — potion icon display (deferred)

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

    // Mouse offsets: center - mouse
    float f5 = static_cast<float>(l + 51) - mouseX_f;
    float f6 = static_cast<float>((i1 + 75) - 50) - mouseY_f;

    glRotatef(135.0f, 0.0f, 1.0f, 0.0f);
    RenderHelper::enableStandardItemLighting();
    glRotatef(-135.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(-(static_cast<float>(atan(f6 / 40.0)) * 20.0f), 1.0f, 0.0f, 0.0f);

    // Set entity rotation for preview
    player->renderYawOffset = static_cast<float>(atan(f5 / 40.0)) * 20.0f;
    player->rotationYaw = static_cast<float>(atan(f5 / 40.0)) * 40.0f;
    player->rotationPitch = -(static_cast<float>(atan(f6 / 40.0)) * 20.0f);

    glTranslatef(0.0f, static_cast<float>(player->yOffset), 0.0f);
    RenderManager::getInstance()->playerViewY = 180.0f;
    RenderManager::getInstance()->renderEntityWithPosYaw(player, 0.0, 0.0, 0.0, 0.0f, 1.0f);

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
    fontRenderer->drawString("Crafting", 86, 16, 0x404040);
}

} // namespace RevisionEngine

