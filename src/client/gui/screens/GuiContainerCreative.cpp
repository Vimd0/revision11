#include "client/gui/screens/GuiContainerCreative.h"

#include "world/inventory/ContainerCreative.h"
#include "world/entity/player/EntityPlayer.h"
#include "client/gui/FontRenderer.h"
#include "client/gui/screens/GuiInventory.h"
#include "world/inventory/InventoryBasic.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "client/gamemode/PlayerController.h"
#include "client/renderer/RenderEngine.h"
#include "world/inventory/Slot.h"
#include "platform/GL.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

static InventoryBasic s_creativeInventory("tmp", 72);

GuiContainerCreative::GuiContainerCreative(EntityPlayer* entityplayer) : GuiContainer(new ContainerCreative(entityplayer)), currentScroll(0.0f), isScrolling(false), wasClicking(false)
{
    allowUserInput = true;
    entityplayer->triggerAchievement(nullptr);  // AchievementList.openInventory deferred
    ySize = 208;
}

void GuiContainerCreative::updateScreen()
{
    if (!mc->playerController->isInCreativeMode())
    {
        mc->displayGuiScreen(new GuiInventory(mc->thePlayer));
    }
}

void GuiContainerCreative::initGui()
{
    if (!mc->playerController->isInCreativeMode())
    {
        mc->displayGuiScreen(new GuiInventory(mc->thePlayer));
        return;
    }
    GuiContainer::initGui();
    controlList.clear();
}

void GuiContainerCreative::handleMouseClick(Slot* slot, int, int j, bool flag)
{
    if (slot != nullptr)
    {
        if (slot->inventory == &s_creativeInventory)
        {
            // Clicking on the catalog: clone items to cursor (infinite supply)
            InventoryPlayer* inventoryplayer = mc->thePlayer->inventory;
            ItemStack* itemstack1 = inventoryplayer->getItemStack();
            ItemStack* itemstack4 = slot->getStack();

            if (itemstack1 != nullptr && itemstack4 != nullptr &&
                itemstack1->itemID == itemstack4->itemID)
            {
                if (j == 0)
                {
                    if (flag)
                    {
                        itemstack1->stackSize = itemstack1->getMaxStackSize();
                    }
                    else if (itemstack1->stackSize < itemstack1->getMaxStackSize())
                    {
                        itemstack1->stackSize++;
                    }
                }
                else
                {
                    if (itemstack1->stackSize <= 1)
                    {
                        // The cursor owns this stack; the catalog keeps its
                        // own copies, so nothing else references it.
                        inventoryplayer->setItemStack(nullptr);
                        releaseItemInUseBeforeDelete(itemstack1);
                        delete itemstack1;
                    }
                    else
                    {
                        itemstack1->stackSize--;
                    }
                }
            }
            else if (itemstack1 != nullptr)
            {
                // Picking a different catalog entry drops the stack that was
                // on the cursor. It used to be leaked here once per click.
                inventoryplayer->setItemStack(nullptr);
                releaseItemInUseBeforeDelete(itemstack1);
                delete itemstack1;
            }
            else if (itemstack4 == nullptr)
            {
                inventoryplayer->setItemStack(nullptr);
            }
            else
            {
                inventoryplayer->setItemStack(ItemStack::copyItemStack(itemstack4));
                ItemStack* itemstack2 = inventoryplayer->getItemStack();
                if (flag)
                {
                    itemstack2->stackSize = itemstack2->getMaxStackSize();
                }
            }
        }
        else
        {
            // Clicking on the hotbar: normal slot click
            inventorySlots->slotClick(slot->slotNumber, j, flag, mc->thePlayer);
            Slot* clicked = inventorySlots->getSlot(slot->slotNumber);
            ItemStack* itemstack = clicked != nullptr ? clicked->getStack() : nullptr;
            mc->playerController->func_35637_a(itemstack,
                (slot->slotNumber - static_cast<int>(inventorySlots->inventorySlots.size())) + 9 + 36);
        }
    }
    else
    {
        // Clicking on empty space: drop held item
        InventoryPlayer* inventoryplayer1 = mc->thePlayer->inventory;
        if (inventoryplayer1->getItemStack() != nullptr)
        {
            if (j == 0)
            {
                mc->thePlayer->dropPlayerItem(inventoryplayer1->getItemStack());
                mc->playerController->func_35639_a(inventoryplayer1->getItemStack());
                inventoryplayer1->setItemStack(nullptr);
            }
            if (j == 1)
            {
                ItemStack* itemstack3 = inventoryplayer1->getItemStack()->splitStack(1);
                mc->thePlayer->dropPlayerItem(itemstack3);
                mc->playerController->func_35639_a(itemstack3);
                if (inventoryplayer1->getItemStack()->stackSize == 0)
                {
                    inventoryplayer1->setItemStack(nullptr);
                }
            }
        }
    }
}

void GuiContainerCreative::drawGuiContainerForegroundLayer(int, int)
{
    fontRenderer->drawString("Item selection", 8, 6, 0x404040);
}

void GuiContainerCreative::handleMouseInput()
{
    GuiScreen::handleMouseInput();
    int i = mc->getMouseDWheel();
    if (i != 0)
    {
        ContainerCreative* cc = static_cast<ContainerCreative*>(inventorySlots);
        int j = static_cast<int>((cc->itemList.size() / 8 - 8) + 1);
        if (i > 0)
        {
            i = 1;
        }
        if (i < 0)
        {
            i = -1;
        }
        currentScroll -= static_cast<float>(static_cast<double>(i) / static_cast<double>(j));
        if (currentScroll < 0.0f)
        {
            currentScroll = 0.0f;
        }
        if (currentScroll > 1.0f)
        {
            currentScroll = 1.0f;
        }
        cc->scrollTo(currentScroll);
    }
}

void GuiContainerCreative::scrollScreen(float amount)
{
    if (amount == 0.0f || inventorySlots == nullptr)
    {
        return;
    }
    ContainerCreative* cc = static_cast<ContainerCreative*>(inventorySlots);
    const int pages = static_cast<int>((cc->itemList.size() / 8 - 8) + 1);
    if (pages <= 0)
    {
        return;
    }
    currentScroll -= amount / static_cast<float>(pages);
    if (currentScroll < 0.0f)
    {
        currentScroll = 0.0f;
    }
    if (currentScroll > 1.0f)
    {
        currentScroll = 1.0f;
    }
    cc->scrollTo(currentScroll);
}

void GuiContainerCreative::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    if (usesTouchUi())
    {
        // Touch has no held-mouse state.
        if (touchScrolling)
        {
            updateCreativeScroll(mouseY);
        }
    }
    else
    {
        const bool flag = mc->isMouseButtonDown(0);
        const int i1 = guiLeft + 155;
        const int j1 = guiTop + 17;
        const int k1 = i1 + 14;
        const int l1 = j1 + 160 + 2;
        if (!wasClicking && flag && mouseX >= i1 && mouseY >= j1 && mouseX < k1 && mouseY < l1)
        {
            isScrolling = true;
        }
        if (!flag)
        {
            isScrolling = false;
        }
        wasClicking = flag;
        if (isScrolling)
        {
            updateCreativeScroll(mouseY);
        }
    }
    GuiContainer::drawScreen(mouseX, mouseY, partialTicks);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(2896);
}

bool GuiContainerCreative::isCreativeSliderHit(int mouseX, int mouseY) const
{
    const int x = guiLeft + 155;
    const int y = guiTop + 17;
    return mouseX >= x && mouseX < x + 14 && mouseY >= y && mouseY < y + 162;
}

void GuiContainerCreative::updateCreativeScroll(int mouseY)
{
    const int top = guiTop + 17 + 8;
    const int height = 160 + 2 - 16;
    currentScroll = static_cast<float>(mouseY - top) / static_cast<float>(height);
    if (currentScroll < 0.0f)
    {
        currentScroll = 0.0f;
    }
    if (currentScroll > 1.0f)
    {
        currentScroll = 1.0f;
    }
    static_cast<ContainerCreative*>(inventorySlots)->scrollTo(currentScroll);
}

void GuiContainerCreative::mouseClicked(int mouseX, int mouseY, int button)
{
    if (usesTouchUi() && button == 0 && isCreativeSliderHit(mouseX, mouseY))
    {
        touchScrolling = true;
        updateCreativeScroll(mouseY);
        return;
    }
    GuiContainer::mouseClicked(mouseX, mouseY, button);
}

void GuiContainerCreative::mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick)
{
    if (usesTouchUi() && touchScrolling)
    {
        updateCreativeScroll(mouseY);
        return;
    }
    GuiContainer::mouseClickMove(mouseX, mouseY, clickedButton, timeSinceLastClick);
}

void GuiContainerCreative::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    if (usesTouchUi() && touchScrolling)
    {
        updateCreativeScroll(mouseY);
        touchScrolling = false;
        return;
    }
    GuiContainer::mouseMovedOrUp(mouseX, mouseY, button);
}

void GuiContainerCreative::drawGuiContainerBackgroundLayer(float, int, int)
{
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    int k = mc->renderEngine->getTexture("/gui/allitems.png");
    mc->renderEngine->bindTexture(k);
    int l = guiLeft;
    int i1 = guiTop;
    drawTexturedModalRect(l, i1, 0, 0, xSize, ySize);

    int k1 = i1 + 17;
    int l1 = k1 + 160 + 2;
    drawTexturedModalRect(l + 154, i1 + 17 + static_cast<int>(static_cast<float>(l1 - k1 - 17) * currentScroll), 0, 208, 16, 16);
}

InventoryBasic* GuiContainerCreative::getInventory()
{
    return &s_creativeInventory;
}

} // namespace RevisionEngine

