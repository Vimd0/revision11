#include "gui/GuiContainer.h"

#include "inventory/Container.h"
#include "entity/EntityPlayer.h"
#include "item/EnumRarity.h"
#include "renderer/FontRenderer.h"
#include "inventory/InventoryPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "renderer/OpenGlHelper.h"
#include "entity/PlayerController.h"
#include "renderer/RenderEngine.h"
#include "renderer/RenderHelper.h"
#include "renderer/RenderItem.h"
#include "renderer/Tessellator.h"
#include "inventory/Slot.h"
#include "common/StatCollector.h"
#include "util/GameSettings.h"
#include "platform/GL.h"

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

#include <chrono>
#include <cstdio>
#include <typeinfo>

#include "client/Minecraft.h"

namespace RevisionEngine
{

namespace
{
long long currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}
} // namespace

static RenderItem itemRender;
static ItemStack* const zStack = new ItemStack(0, 0, 0);

GuiContainer::GuiContainer(Container* container) : xSize(176), ySize(166), inventorySlots(container), guiLeft(0), guiTop(0), theSlot(nullptr), dragSplitting(false), ignoreMouseUp(true), dragSplittingLimit(0), clickedSlot(nullptr), isRightMouseClick(false), draggedStack(nullptr), draggedStackCount(0), returningStack(nullptr), returningStackDestSlot(nullptr), returningStackTime(0), returningStackStartX(0), returningStackStartY(0), returningStackSpeed(0), dragSplittingButton(0), dragSplittingRemnant(0), lastClickTime(0), lastClickSlot(nullptr), lastClickButton(0), doubleClick(false), shiftClickedSlot(nullptr), field_92033_y(nullptr), field_92032_z(0), ownsContainer(true)
{
}

GuiContainer::~GuiContainer()
{
    if (ownsContainer && inventorySlots != nullptr)
    {
        delete inventorySlots;
        inventorySlots = nullptr;
    }
}

void GuiContainer::initGui()
{
    GuiScreen::initGui();
    std::fprintf(stderr, "Container screen: %s\n", typeid(*this).name());
    mc->thePlayer->craftingInventory = inventorySlots;
    guiLeft = (width - xSize) / 2;
    guiTop = (height - ySize) / 2;
}

void GuiContainer::drawDefaultBackground()
{
    GuiScreen::drawDefaultBackground();
}

void GuiContainer::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    int i = guiLeft;
    int j = guiTop;
    drawGuiContainerBackgroundLayer(partialTicks, mouseX, mouseY);

    // func_41089_c sets up lighting in a rotated coordinate frame
    // (-30° Y, 165° X) so block faces get correct directional shading.
    RenderHelper::func_41089_c();
    glPushMatrix();
    glTranslatef(static_cast<float>(i), static_cast<float>(j), 0.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(32826);
    theSlot = nullptr;

    // Set lightmap to bright so slot items render at full brightness
    int lightU = 240;
    int lightV = 240;
    OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled,
        static_cast<float>(lightU), static_cast<float>(lightV));
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    // Header text/labels drawn BEFORE the slot items and the dragged cursor
    // item so block/item graphics composite on top of the title. Depth test is
    // off so the labels stay legible everywhere; the items drawn afterwards
    // pass GL_LEQUAL and overwrite them wherever they overlap.
    glDisable(32826);
    RenderHelper::disableStandardItemLighting();
    glDisable(2929);
    drawGuiContainerForegroundLayer(mouseX, mouseY);
    glEnable(32826);
    RenderHelper::func_41089_c();
    glEnable(2929);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    // Container slot items/blocks/text always render at full opacity.
    // The HUD Opacity option only fades the in-game HUD, not inventories.
    glEnable(3042);
    glBlendFunc(770, 771);
    itemRender.guiAlpha = 1.0f;

    for (int k = 0; k < inventorySlots->inventorySlots.size(); k++)
    {
        Slot* slot1 = inventorySlots->inventorySlots[k];
        drawSlot(slot1);

        if (isPointInRegion(slot1->xDisplayPosition, slot1->yDisplayPosition, 16, 16, mouseX, mouseY))
        {
            theSlot = slot1;
            glDisable(2896);
            glDisable(2929);
            int l1 = slot1->xDisplayPosition;
            int i2 = slot1->yDisplayPosition;
            drawGradientRect(l1, i2, l1 + 16, i2 + 16, 0x80ffffff, 0x80ffffff);
            // drawGradientRect leaves blending off. Every slot item after the
            // hovered one is drawn before the next highlight, so without this
            // their translucent textures (ice, glass) turn fully opaque.
            glEnable(3042);
            glBlendFunc(770, 771);
            glEnable(2896);
            glEnable(2929);
        }
    }

    InventoryPlayer* inventoryplayer = mc->thePlayer->inventory;
    ItemStack* cursorStack = inventoryplayer->getItemStack();
    ItemStack* floatingStack = draggedStack != nullptr ? draggedStack : cursorStack;
    if (floatingStack != nullptr)
    {
        // Java: x offset 8 for both; y offset 16 for a dragged stack so it sits
        // above the finger, 8 for the normal cursor stack.
        const int offsetY = draggedStack != nullptr ? 16 : 8;
        ItemStack* renderStack = floatingStack;
        if (draggedStack != nullptr && isRightMouseClick)
        {
            // Java halves the drawn stack for a right-click touchscreen drag.
            renderStack = floatingStack->copy();
            renderStack->stackSize = (renderStack->stackSize + 1) / 2;
        }
        else if (draggedStack != nullptr && draggedStackCount > 0 && draggedStackCount != floatingStack->stackSize)
        {
            // Drag-splitting decrements the count left on the finger; show that
            // remainder rather than the slot's original amount.
            renderStack = floatingStack->copy();
            renderStack->stackSize = draggedStackCount;
        }

        drawItemStack(renderStack, mouseX - i - 8, mouseY - j - offsetY, "");

        if (renderStack != floatingStack)
        {
            delete renderStack;
        }
    }

    if (returningStack != nullptr && returningStackDestSlot != nullptr)
    {
        float progress = static_cast<float>(currentTimeMillis() - returningStackTime) / 100.0f;
        if (progress >= 1.0f)
        {
            progress = 1.0f;
            returningStack = nullptr;
        }
        else
        {
            const int dx = returningStackDestSlot->xDisplayPosition - returningStackStartX;
            const int dy = returningStackDestSlot->yDisplayPosition - returningStackStartY;
            const int x = returningStackStartX + static_cast<int>(static_cast<float>(dx) * progress);
            const int y = returningStackStartY + static_cast<int>(static_cast<float>(dy) * progress);
            drawItemStack(returningStack, x, y, "");
        }
    }
    itemRender.guiAlpha = 1.0f;
    Tessellator::setColorAlphaMultiplier(1.0f);

    // GL state cleanup before the tooltip pass (header text was already
    // drawn before the slot items above, so no text needs lighting/depth here).
    glDisable(32826);
    RenderHelper::disableStandardItemLighting();
    glDisable(2896);
    glDisable(2929);

    // tooltip (inside matrix, zLevel=300)
    if (inventoryplayer->getItemStack() == nullptr && theSlot != nullptr && theSlot->getHasStack())
    {
        renderTooltip(mouseX, mouseY);
    }

    glPopMatrix();
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
    // Do not leave GL_LIGHTING enabled: the world render assumes lighting is
    // off at the start of the frame, otherwise the sky darkens after a container is opened.
    RenderHelper::disableStandardItemLighting();
    glEnable(2929);
}

void GuiContainer::drawGuiContainerForegroundLayer(int, int)
{
}

bool GuiContainer::isPointInRegion(int rectX, int rectY, int rectW, int rectH, int pointX, int pointY)
{
    int i1 = pointX - guiLeft;
    int j1 = pointY - guiTop;
    return i1 >= rectX - 1 && i1 < rectX + rectW + 1 && j1 >= rectY - 1 && j1 < rectY + rectH + 1;
}

Slot* GuiContainer::getSlotAtPosition(int x, int y)
{
    for (int i = 0; i < inventorySlots->inventorySlots.size(); i++)
    {
        Slot* slot = inventorySlots->inventorySlots[i];
        if (isPointInRegion(slot->xDisplayPosition, slot->yDisplayPosition, 16, 16, x, y))
        {
            return slot;
        }
    }
    return nullptr;
}

void GuiContainer::drawSlot(Slot* slot)
{
    int i = slot->xDisplayPosition;
    int j = slot->yDisplayPosition;
    ItemStack* itemstack = slot->getStack();

    ItemStack* halfStack = nullptr;
    if (slot == clickedSlot && draggedStack != nullptr && !isRightMouseClick)
    {
        itemstack = nullptr;
    }
    else if (slot == clickedSlot && draggedStack != nullptr && isRightMouseClick && itemstack != nullptr)
    {
        halfStack = itemstack->copy();
        halfStack->stackSize /= 2;
        itemstack = halfStack;
    }
    else if (slot == clickedSlot && !dragSplittingSlots.empty() && dragSplitting)
    {
        itemstack = nullptr;
    }

    zLevel = 100.0f;
    itemRender.zLevel = 100.0f;

    if (itemstack == nullptr)
    {
        int k = slot->getBackgroundIconIndex();
        if (k >= 0)
        {
            // empty slot — just toggle GL_LIGHTING, no GL_BLEND/DEPTH changes
            glDisable(2896);
            mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/items.png"));
            drawTexturedModalRect(i, j, k % 16 * 16, k / 16 * 16, 16, 16);
            glEnable(2896);
        }
    }
    else
    {
        itemRender.renderItemIntoGUI(fontRenderer, mc->renderEngine, itemstack, i, j);
        itemRender.renderItemOverlayIntoGUI(fontRenderer, mc->renderEngine, itemstack, i, j);
    }

    if (!slot->isEnabled())
    {
        RenderHelper::disableStandardItemLighting();
        glDisable(2929);
        drawRect(i, j, i + 16, j + 16, 0x80FF0000);
        glEnable(2929);
        RenderHelper::enableStandardItemLighting();
    }

    itemRender.zLevel = 0.0f;
    zLevel = 0.0f;
    delete halfStack;
}

void GuiContainer::drawItemStack(ItemStack* itemstack, int x, int y, const std::string& altText)
{
    glTranslatef(0.0f, 0.0f, 32.0f);
    zLevel = 200.0f;
    itemRender.zLevel = 200.0f;
    itemRender.renderItemIntoGUI(fontRenderer, mc->renderEngine, itemstack, x, y);
    // Java 1.5.2 drawItemStack draws the overlay 8 pixels higher while a touchscreen
    // drag stack is floating (the item itself is drawn 8 pixels higher too),
    // so the count/durability stay attached to the item and clear of the finger.
    itemRender.renderItemOverlayIntoGUI(fontRenderer, mc->renderEngine, itemstack, x, y - (draggedStack != nullptr ? 8 : 0), altText);
    itemRender.zLevel = 0.0f;
    zLevel = 0.0f;
    glTranslatef(0.0f, 0.0f, -32.0f);
}

void GuiContainer::mouseClicked(int mouseX, int mouseY, int mouseButton)
{
    GuiScreen::mouseClicked(mouseX, mouseY, mouseButton);
    if (mouseButton == 0 || mouseButton == 1)
    {
        Slot* slot = getSlotAtPosition(mouseX, mouseY);
        int l = guiLeft;
        int i1 = guiTop;
        bool flag = mouseX < l || mouseY < i1 || mouseX >= l + xSize || mouseY >= i1 + ySize;
        int j1 = -1;
        if (slot != nullptr)
        {
            j1 = slot->slotNumber;
        }
        if (flag)
        {
            j1 = -999;
        }

        // Java: touchscreen + outside click with an empty cursor closes the GUI.
        if (mc->gameSettings->touchscreen && flag && mc->thePlayer->inventory->getItemStack() == nullptr)
        {
            mc->displayGuiScreen(nullptr);
            return;
        }

        if (j1 != -1)
        {
            if (mc->gameSettings->touchscreen)
            {
                // Java: a touchscreen tap only records the picked slot; the
                // slotClick runs on the release at the target position.
                if (slot != nullptr && slot->getHasStack())
                {
                    clickedSlot = slot;
                    draggedStack = nullptr;
                    isRightMouseClick = mouseButton == 1;
                }
                else
                {
                    clickedSlot = nullptr;
                }
            }
            else
            {
                bool flag1 = j1 != -999 && (getModifiers() & 1);
                handleMouseClick(slot, j1, mouseButton, flag1);
            }
        }
    }
}

static bool touchscreenSlotCanAccept(Slot* slot, ItemStack* stack)
{
    bool flag = slot == nullptr || !slot->getHasStack();
    if (slot != nullptr && slot->getHasStack() && stack != nullptr &&
        slot->getStack()->isItemEqual(stack))
    {
        flag |= slot->getStack()->stackSize + stack->stackSize <= stack->getMaxStackSize();
    }
    return flag;
}

void GuiContainer::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    Slot* slot = getSlotAtPosition(mouseX, mouseY);
    int l = guiLeft;
    int i1 = guiTop;
    bool flag = mouseX < l || mouseY < i1 || mouseX >= l + xSize || mouseY >= i1 + ySize;
    int j1 = -1;
    if (slot != nullptr)
    {
        j1 = slot->slotNumber;
    }
    if (flag)
    {
        j1 = -999;
    }

    if (mc->gameSettings->touchscreen && clickedSlot != nullptr && (button == 0 || button == 1))
    {
        // Java touchscreen release: moving to another slot merges/collects,
        // releasing on the same slot places the stack back.
        if (draggedStack == nullptr && slot != clickedSlot)
        {
            draggedStack = clickedSlot->getHasStack() ? clickedSlot->getStack() : nullptr;
        }
        const bool flag1 = touchscreenSlotCanAccept(slot, draggedStack);
        if (j1 != -1 && draggedStack != nullptr && flag1)
        {
            handleMouseClick(clickedSlot, clickedSlot->slotNumber, button, false);
            handleMouseClick(slot, j1, 0, false);
            if (mc->thePlayer->inventory->getItemStack() != nullptr)
            {
                handleMouseClick(clickedSlot, clickedSlot->slotNumber, button, false);
                // The stack could not be placed: fly it back to the slot it
                // came from, starting under the finger.
                returningStackStartX = mouseX - guiLeft;
                returningStackStartY = mouseY - guiTop;
                returningStackDestSlot = clickedSlot;
                returningStack = draggedStack;
                returningStackTime = currentTimeMillis();
            }
            else
            {
                returningStack = nullptr;
            }
        }
        else if (draggedStack != nullptr)
        {
            returningStackStartX = mouseX - guiLeft;
            returningStackStartY = mouseY - guiTop;
            returningStackDestSlot = clickedSlot;
            returningStack = draggedStack;
            returningStackTime = currentTimeMillis();
        }
        draggedStack = nullptr;
        draggedStackCount = 0;
        clickedSlot = nullptr;
        return;
    }

    (void)mouseX;
    (void)mouseY;
    if (button != -1 && (button == 0 || button == 1))
    {
        if (dragSplitting)
        {
            // Finalize drag-splitting
            dragSplitting = false;
            if (!dragSplittingSlots.empty())
            {
                // Drop remaining on ground
                ItemStack* remaining = mc->thePlayer->inventory->getItemStack();
                if (remaining != nullptr)
                {
                    mc->thePlayer->dropPlayerItem(remaining);
                    mc->thePlayer->inventory->setItemStack(nullptr);
                }
            }
            dragSplittingSlots.clear();
        }

    }
}

void GuiContainer::mouseClickMove(int mouseX, int mouseY, int clickedButton, long)
{
    Slot* slot = getSlotAtPosition(mouseX, mouseY);
    ItemStack* itemstack = mc->thePlayer->inventory->getItemStack();

    if (clickedSlot != nullptr && mc->gameSettings->touchscreen)
    {
        // Java func_85041_a touchscreen path: throttled drag-splitting
        // (one item every 500ms after a 750ms head start).
        if (clickedButton == 0 || clickedButton == 1)
        {
            if (draggedStack == nullptr)
            {
                if (slot != clickedSlot && clickedSlot->getHasStack())
                {
                    // Java copies the stack here; the pointer stays owned by
                    // the slot so no copy needs to be freed later.
                    draggedStack = clickedSlot->getStack();
                    draggedStackCount = draggedStack->stackSize;
                }
            }
            else if (draggedStackCount > 1 && slot != nullptr && touchscreenSlotCanAccept(slot, draggedStack))
            {
                const long l = SDL_GetTicks();
                if (field_92033_y == slot)
                {
                    if (l - field_92032_z > 500)
                    {
                        handleMouseClick(clickedSlot, clickedSlot->slotNumber, 0, false);
                        handleMouseClick(slot, slot->slotNumber, 1, false);
                        handleMouseClick(clickedSlot, clickedSlot->slotNumber, 0, false);
                        field_92032_z = l + 750;
                        --draggedStackCount;
                    }
                }
                else
                {
                    field_92033_y = slot;
                    field_92032_z = l;
                }
            }
        }
        return;
    }

    if (dragSplitting && slot != nullptr && itemstack != nullptr && clickedButton == 0)
    {
        // Distribute items from cursor across drag-splitting slots
        if (dragSplittingSlots.size() > 0)
        {
            int itemsPerSlot = dragSplittingRemnant / static_cast<int>(dragSplittingSlots.size());

            for (Slot* splitSlot : dragSplittingSlots)
            {
                if (splitSlot != nullptr && splitSlot->isEnabled() && splitSlot->getHasStack() &&
                    splitSlot->getStack()->itemID == itemstack->itemID &&
                    (!itemstack->getHasSubtypes() || splitSlot->getStack()->getItemDamage() == itemstack->getItemDamage()) &&
                    ItemStack::func_46154_a(splitSlot->getStack(), itemstack))
                {
                    int targetSize = splitSlot->getStack()->stackSize + itemsPerSlot;
                    if (targetSize > dragSplittingLimit)
                    {
                        targetSize = dragSplittingLimit;
                    }
                    if (targetSize < itemstack->stackSize)
                    {
                        dragSplittingRemnant += targetSize;
                    }
                    splitSlot->putStack(new ItemStack(itemstack->itemID, targetSize, itemstack->getItemDamage()));
                }
            }

            if (itemstack->stackSize != dragSplittingRemnant)
            {
                dragSplittingRemnant = itemstack->stackSize - dragSplittingRemnant;
            }
            dragSplittingRemnant = func_85144_a(dragSplittingRemnant);
        }

        // Start tracking this slot if not already in the set
        if (slot->isEnabled() && !dragSplittingSlots.empty())
        {
            dragSplittingSlots.insert(slot);
        }
    }
}

void GuiContainer::keyTyped(const std::string&, int keyCode)
{
    if (keyCode == 1 || keyCode == mc->gameSettings->keyBindInventory->keyCode)
    {
        mc->thePlayer->closeScreen();
        if (mc->currentScreen == nullptr && inventorySlots == nullptr)
        {
            return;
        }
    }

    if (theSlot != nullptr && theSlot->getHasStack() && keyCode == 57)
    {
        if (mc->thePlayer->inventory->getItemStack() != nullptr)
        {
            handleMouseClick(theSlot, theSlot->slotNumber, 0, true);
        }
        else
        {
            handleMouseClick(theSlot, theSlot->slotNumber, 0, false);
        }
        return;
    }

    if (theSlot != nullptr && theSlot->getHasStack())
    {
        if (keyCode == mc->gameSettings->keyBindPickBlock->keyCode)
        {
            // Pick block: deferred to creative mode
        }
    }
}

void GuiContainer::updateScreen()
{
    GuiScreen::updateScreen();
    if (mc->thePlayer != nullptr && !mc->thePlayer->isEntityAlive())
    {
        mc->thePlayer->closeScreen();
    }
}

void GuiContainer::onGuiClosed()
{
    if (mc->thePlayer != nullptr && inventorySlots != nullptr)
    {
        inventorySlots->onCraftGuiClosed(mc->thePlayer);
        mc->playerController->func_20086_a(inventorySlots->windowId, mc->thePlayer);
        if (ownsContainer)
        {
            delete inventorySlots;
            inventorySlots = nullptr;
        }
    }
    // Drop every cached pointer that references the reclaimed container's
    // slots/stacks so a stray queued keyTyped/mouse event can never dereference
    // a freed Slot (defensive: drawScreen would re-derive theSlot anyway).
    theSlot = nullptr;
    clickedSlot = nullptr;
    lastClickSlot = nullptr;
    returningStackDestSlot = nullptr;
    draggedStack = nullptr;
    returningStack = nullptr;
    shiftClickedSlot = nullptr;
    dragSplittingSlots.clear();
    field_92033_y = nullptr;
}

bool GuiContainer::doesGuiPauseGame()
{
    return false;
}

void GuiContainer::handleMouseClick(Slot* slot, int slotId, int mouseButton, bool shift)
{
    if (slot != nullptr)
    {
        slotId = slot->slotNumber;
    }
    mc->playerController->windowClick(inventorySlots->windowId, slotId, mouseButton, shift, mc->thePlayer);
}

int GuiContainer::getModifiers()
{
    int mods = 0;
    SDL_Keymod sdlMods = SDL_GetModState();
    if (sdlMods & (KMOD_LSHIFT | KMOD_RSHIFT)) mods |= 1;
    if (sdlMods & (KMOD_LCTRL | KMOD_RCTRL)) mods |= 2;
    if (sdlMods & (KMOD_LALT | KMOD_RALT)) mods |= 4;
    return mods;
}

void GuiContainer::updateCraftingInventorySlot(Container*, int, ItemStack*)
{
}

void GuiContainer::updateCraftingInventoryInfo(Container*, int, int)
{
}

void GuiContainer::func_85141_a(ItemStack*, int, int, bool)
{
    // Deferred: creative inventory drag-splitting tooltip
}

int GuiContainer::func_85144_a(int i)
{
    if (dragSplitting)
    {
        ItemStack* held = mc->thePlayer->inventory->getItemStack();
        if (held != nullptr)
        {
            int maxStack = held->getMaxStackSize();
            if (i > maxStack)
            {
                i = maxStack;
            }
        }
    }
    return i;
}

void GuiContainer::renderTooltip(int mouseX, int mouseY)
{
    if (theSlot == nullptr || !theSlot->getHasStack())
    {
        return;
    }

    ItemStack* itemstack = theSlot->getStack();
    std::vector<std::string> textLines = itemstack->getItemNameandInformation();

    if (textLines.empty())
    {
        return;
    }

    int rarityColor = enumRarityColor(itemstack->func_40707_s());
    const std::string hex = "0123456789abcdef";
    for (std::size_t i = 0; i < textLines.size(); i++)
    {
        if (i == 0)
        {
            textLines[i] = "\247" + std::string(1, hex[static_cast<std::size_t>(rarityColor & 0xF)]) + textLines[i];
        }
        else
        {
            textLines[i] = "\247" "7" + textLines[i];
        }
    }

    drawHoveringText(textLines, mouseX - guiLeft, mouseY - guiTop, fontRenderer);
}

void GuiContainer::drawHoveringText(const std::vector<std::string>& textLines, int x, int y, FontRenderer* font)
{
    if (textLines.empty())
    {
        return;
    }

    int i = 0;
    for (const auto& line : textLines)
    {
        int j = font->getStringWidth(line);
        if (j > i)
        {
            i = j;
        }
    }

    int k = x + 12;
    int l = y - 12;
    int i1 = 8;
    if (textLines.size() > 1)
    {
        i1 += 2 + (static_cast<int>(textLines.size()) - 1) * 10;
    }

    // Java func_102021_a: flip to the left of the cursor when the box would
    // cross the right screen edge, and clamp against the bottom edge.
    if (k + i > width)
    {
        k -= 28 + i;
    }
    if (l + i1 + 6 > height)
    {
        l = height - i1 - 6;
    }

    float f = zLevel;
    zLevel = 300.0f;
    itemRender.zLevel = 300.0f;

    int j1 = -267386864;
    drawGradientRect(k - 3, l - 4, k + i + 3, l - 3, j1, j1);
    drawGradientRect(k - 3, l + i1 + 3, k + i + 3, l + i1 + 4, j1, j1);
    drawGradientRect(k - 3, l - 3, k + i + 3, l + i1 + 3, j1, j1);
    drawGradientRect(k - 4, l - 3, k - 3, l + i1 + 3, j1, j1);
    drawGradientRect(k + i + 3, l - 3, k + i + 4, l + i1 + 3, j1, j1);

    int l1 = 1347420415;
    int j2 = (l1 & 0xfefefe) >> 1 | l1 & 0xff000000;
    drawGradientRect(k - 3, (l - 3) + 1, (k - 3) + 1, (l + i1 + 3) - 1, l1, j2);
    drawGradientRect(k + i + 2, (l - 3) + 1, k + i + 3, (l + i1 + 3) - 1, l1, j2);
    drawGradientRect(k - 3, l - 3, k + i + 3, (l - 3) + 1, l1, l1);
    drawGradientRect(k - 3, l + i1 + 2, k + i + 3, l + i1 + 3, j2, j2);

    int k1 = -1;
    for (int i2 = 0; i2 < static_cast<int>(textLines.size()); i2++)
    {
        font->drawStringWithShadow(textLines[i2], k, l, k1);
        if (i2 == 0)
        {
            l += 2;
        }
        l += 10;
    }

    zLevel = f;
    itemRender.zLevel = 0.0f;
}

} // namespace RevisionEngine

