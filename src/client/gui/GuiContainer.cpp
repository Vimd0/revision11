#include "client/gui/GuiContainer.h"

#include "client/gui/screens/GuiContainerCreative.h"
#include "client/gui/screens/GuiIngame.h"
#include "world/inventory/Container.h"
#include "world/inventory/IInventory.h"
#include "world/inventory/InventoryBasic.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/EnumRarity.h"
#include "client/gui/FontRenderer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "client/renderer/OpenGlHelper.h"
#include "client/gamemode/PlayerController.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/entity/RenderItem.h"
#include "client/renderer/Tessellator.h"
#include "world/inventory/Slot.h"
#include "locale/StatCollector.h"
#include "client/GameSettings.h"
#include "platform/GL.h"
#include "platform/AppPlatform.h"

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

#include <algorithm>
#include <chrono>
#include <cmath>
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

constexpr long long TouchSplitHoldMillis = 400;
constexpr long long TouchTooltipVisibleMillis = 750;
constexpr long long TouchTooltipFadeMillis = 250;
constexpr long long TouchDoubleTapMillis = 300;
constexpr long long TouchTransitionMillis = 180;
constexpr int TouchSplitPixelsPerItem = 8;
constexpr int CloseButtonLeftInset = 17;

float smoothStep(float t)
{
    if (t <= 0.0f)
    {
        return 0.0f;
    }
    if (t >= 1.0f)
    {
        return 1.0f;
    }
    return t * t * (3.0f - 2.0f * t);
}

int colorWithAlpha(int color, float alpha)
{
    int a = (color >> 24) & 0xff;
    if (a == 0)
    {
        a = 255;
    }
    int scaled = static_cast<int>(static_cast<float>(a) * alpha);
    if (scaled > 0 && scaled < 4)
    {
        // FontRenderer treats a nearly-zero alpha as opaque; keep fading text
        // on the transparent side of that threshold.
        scaled = 4;
    }
    return (color & 0x00ffffff) | (scaled << 24);
}
} // namespace

static RenderItem itemRender;
static ItemStack* const zStack = new ItemStack(0, 0, 0);

GuiContainer::GuiContainer(Container* container) : xSize(176), ySize(166), inventorySlots(container), guiLeft(0), guiTop(0), theSlot(nullptr), dragSplitting(false), ignoreMouseUp(true), dragSplittingLimit(0), clickedSlot(nullptr), isRightMouseClick(false), draggedStack(nullptr), draggedStackCount(0), returningStack(nullptr), returningStackDestSlot(nullptr), returningStackTime(0), returningStackStartX(0), returningStackStartY(0), returningStackSpeed(0), dragSplittingButton(0), dragSplittingRemnant(0), lastClickTime(0), lastClickSlot(nullptr), lastClickButton(0), doubleClick(false), shiftClickedSlot(nullptr), field_92033_y(nullptr), field_92032_z(0), ownsContainer(true)
{
}

GuiContainer::~GuiContainer()
{
    clearTouchTransitions();
    if (ownsContainer && inventorySlots != nullptr)
    {
        delete inventorySlots;
        inventorySlots = nullptr;
    }
}

bool GuiContainer::touchUi() const
{
    return mc != nullptr && mc->gameSettings != nullptr && mc->gameSettings->touchscreen;
}

std::vector<std::string> GuiContainer::tooltipLinesFor(ItemStack* itemstack) const
{
    std::vector<std::string> textLines;
    if (itemstack == nullptr)
    {
        return textLines;
    }
    textLines = itemstack->getItemNameandInformation();
    if (textLines.empty())
    {
        return textLines;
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
    return textLines;
}

void GuiContainer::setTouchTooltipVisible(bool visible)
{
    // Pocket UI's selected-item hint is fully opaque for 0.75 s, then eases
    // out over 0.25 s. Hiding early restarts the fade from the current alpha.
    touchTooltipTargetVisible = visible;
    touchTooltipFadeFrom = visible ? 1.0f : touchTooltipAlpha();
    touchTooltipFadeStartMs = currentTimeMillis();
    touchTooltipFadeDurationMs = visible ? TouchTooltipVisibleMillis + TouchTooltipFadeMillis : TouchTooltipFadeMillis;
}

float GuiContainer::touchTooltipAlpha() const
{
    const long long elapsed = currentTimeMillis() - touchTooltipFadeStartMs;
    if (touchTooltipTargetVisible)
    {
        if (elapsed <= TouchTooltipVisibleMillis)
        {
            return 1.0f;
        }
        const long long fadeElapsed = elapsed - TouchTooltipVisibleMillis;
        if (fadeElapsed >= TouchTooltipFadeMillis)
        {
            return 0.0f;
        }
        return 1.0f - smoothStep(static_cast<float>(fadeElapsed) / static_cast<float>(TouchTooltipFadeMillis));
    }
    if (elapsed >= touchTooltipFadeDurationMs)
    {
        return 0.0f;
    }
    const float t = static_cast<float>(elapsed) / static_cast<float>(touchTooltipFadeDurationMs);
    return touchTooltipFadeFrom * (1.0f - smoothStep(t));
}

void GuiContainer::handleTouchTap(int mouseX, int mouseY)
{
    if (mc == nullptr || mc->thePlayer == nullptr || mc->thePlayer->inventory == nullptr || inventorySlots == nullptr)
    {
        return;
    }

    Slot* slot = getSlotAtPosition(mouseX, mouseY);
    if (touchSelectedSlot != nullptr)
    {
        if (slot == touchSelectedSlot)
        {
            const long long now = currentTimeMillis();
            if (touchLastTapSlot == slot && now - touchLastTapTimeMs <= TouchDoubleTapMillis)
            {
                executeTouchDoubleTap(slot);
            }
            else
            {
                // A later single tap cancels. A quick second tap is the
                // touchscreen double-click action.
                clearTouchSelection();
            }
            return;
        }
        if (slot == nullptr)
        {
            if (!isPointInRegion(0, 0, xSize, ySize, mouseX, mouseY))
            {
                // A tap outside the container dismisses the held selection
                // by dropping it into the world.
                dropTouchSelection();
            }
            else
            {
                // Tapping empty title space stops the selection; it does not
                // close the screen or drop the stack.
                clearTouchSelection();
            }
            return;
        }
        if (touchSplitMode)
        {
            executeTouchSplit(slot);
        }
        else
        {
            executeTouchMove(slot);
        }
        return;
    }

    if (slot != nullptr && slot->getHasStack() && slot->isEnabled() && mc->thePlayer->inventory->getItemStack() == nullptr)
    {
        touchSelectedSlot = slot;
        touchSplitMode = false;
        touchSplitCount = 0;
        touchPressX = touchLastX = mouseX;
        touchPressTimeMs = currentTimeMillis();
        touchLastTapSlot = slot;
        touchLastTapTimeMs = touchPressTimeMs;
        touchTooltipLines = tooltipLinesFor(slot->getStack());
        setTouchTooltipVisible(true);
        playMenuClickSound(mc);
    }
}

void GuiContainer::dropTouchSelection()
{
    if (touchSelectedSlot == nullptr || mc == nullptr || mc->thePlayer == nullptr || mc->thePlayer->inventory == nullptr || mc->playerController == nullptr)
    {
        clearTouchSelection();
        return;
    }

    handleMouseClick(touchSelectedSlot, touchSelectedSlot->slotNumber, 0, false);
    InventoryPlayer* inventory = mc->thePlayer->inventory;
    ItemStack* cursor = inventory->getItemStack();
    if (cursor != nullptr)
    {
        mc->thePlayer->dropPlayerItem(cursor);
        mc->playerController->func_35639_a(cursor);
        inventory->setItemStack(nullptr);
    }
    clearTouchSelection();
}

void GuiContainer::clearTouchSelection()
{
    if (touchSelectedSlot != nullptr && touchTooltipLines.empty() && touchSelectedSlot->getHasStack())
    {
        touchTooltipLines = tooltipLinesFor(touchSelectedSlot->getStack());
    }
    touchSelectedSlot = nullptr;
    touchPointerDown = false;
    touchSplitMode = false;
    touchSplitCount = 0;
    setTouchTooltipVisible(false);
}

void GuiContainer::updateTouchHold()
{
    if (!touchUi() || !touchPointerDown || touchSelectedSlot == nullptr || touchSplitMode)
    {
        return;
    }
    // The creative catalog is an infinite source, not a stack that can be
    // halved or swapped back into another occupied slot.
    if (isCreativeCatalogSlot(touchSelectedSlot))
    {
        return;
    }
    ItemStack* stack = touchSelectedSlot->getStack();
    if (stack == nullptr || stack->stackSize <= 1 || !touchSelectedSlot->isItemValid(stack))
    {
        return;
    }
    if (currentTimeMillis() - touchPressTimeMs < TouchSplitHoldMillis)
    {
        return;
    }

    touchSplitMode = true;
    // Feedback belongs to entering split mode, not to dropping the split
    // stack later (which also fires for ordinary moves).
    if (mc == nullptr || mc->gameSettings == nullptr || mc->gameSettings->vibration)
    {
        RevisionEngine::platform::AppPlatform::get().vibrate(24);
    }
    touchSplitCount = (stack->stackSize + 1) / 2;
    if (touchSplitCount >= stack->stackSize)
    {
        touchSplitCount = stack->stackSize - 1;
    }
    if (touchSplitCount < 1)
    {
        touchSplitCount = 1;
    }
    if (touchSplitCount > 64)
    {
        touchSplitCount = 64;
    }
    touchSplitBaseCount = touchSplitCount;
    updateTouchSplitFromPointer(touchLastX);
    // The ordinary item tooltip leaves; the compact split count takes over
    // above the selected slot for the remainder of the selection.
    setTouchTooltipVisible(false);
}

void GuiContainer::updateTouchSplitFromPointer(int mouseX)
{
    if (!touchSplitMode || touchSelectedSlot == nullptr)
    {
        return;
    }
    ItemStack* stack = touchSelectedSlot->getStack();
    if (stack == nullptr)
    {
        return;
    }
    int maxSplit = stack->stackSize > 1 ? stack->stackSize - 1 : 1;
    if (maxSplit > 64)
    {
        maxSplit = 64;
    }
    const int delta = (mouseX - touchPressX) / TouchSplitPixelsPerItem;
    int count = touchSplitBaseCount + delta;
    if (count < 1)
    {
        count = 1;
    }
    if (count > maxSplit)
    {
        count = maxSplit;
    }
    touchSplitCount = count;
}

bool GuiContainer::sameTouchStack(ItemStack* first, ItemStack* second) const
{
    if (first == nullptr || second == nullptr || first->itemID != second->itemID)
    {
        return false;
    }
    if ((first->getHasSubtypes() || second->getHasSubtypes()) &&
        first->getItemDamage() != second->getItemDamage())
    {
        return false;
    }
    return ItemStack::func_46154_a(first, second);
}

int GuiContainer::touchMergeLimit(Slot* slot, ItemStack* stack) const
{
    if (slot == nullptr || stack == nullptr)
    {
        return 0;
    }
    int limit = slot->getSlotStackLimit();
    const int maxStack = stack->getMaxStackSize();
    if (limit > maxStack)
    {
        limit = maxStack;
    }
    return limit;
}

void GuiContainer::releaseItemInUseBeforeDelete(ItemStack* stack)
{
    if (stack == nullptr || mc == nullptr || mc->thePlayer == nullptr)
    {
        return;
    }
    if (mc->thePlayer->getItemInUse() == stack)
    {
        mc->thePlayer->clearItemInUse();
    }
}

void GuiContainer::executeTouchMove(Slot* target)
{
    Slot* source = touchSelectedSlot;
    if (source == nullptr || target == nullptr || source == target || !source->getHasStack() || !target->isEnabled())
    {
        clearTouchSelection();
        return;
    }

    ItemStack* sourceStack = source->getStack();
    ItemStack* targetStack = target->getStack();

    if (isCreativeCatalogSlot(source))
    {
        if (isPlayerHotbarSlot(target))
        {
            ItemStack* copy = ItemStack::copyItemStack(sourceStack);
            if (copy != nullptr)
            {
                ItemStack* old = target->getStack();
                target->putStack(copy);
                releaseItemInUseBeforeDelete(old);
                delete old;
                startTouchTransition(target, sourceStack, copy->stackSize, source->xDisplayPosition, source->yDisplayPosition);
            }
        }
        clearTouchSelection();
        return;
    }
    if (isCreativeCatalogSlot(target))
    {
        // The catalog is an infinite source, never a destination. Dropping a
        // hotbar stack on it does nothing; a hotbar entry is deleted by
        // double tapping that slot instead.
        clearTouchSelection();
        return;
    }

    const bool sameItem = targetStack != nullptr && sameTouchStack(sourceStack, targetStack);
    if (!target->isItemValid(sourceStack) || sourceStack->stackSize > target->getSlotStackLimit())
    {
        clearTouchSelection();
        return;
    }
    // A merge only needs the destination to accept the source. Result slots
    // reject every stack by design, so requiring the reverse direction here
    // used to block moving a crafted result onto a matching stack.
    if (!sameItem && targetStack != nullptr && (!source->isItemValid(targetStack) || targetStack->stackSize > source->getSlotStackLimit()))
    {
        clearTouchSelection();
        return;
    }
    int targetSpace = 0;
    if (sameItem)
    {
        targetSpace = touchMergeLimit(target, targetStack) - targetStack->stackSize;
        if (targetSpace <= 0)
        {
            // The destination is already full; there is no remainder to move.
            clearTouchSelection();
            return;
        }
    }

    const int sourceX = source->xDisplayPosition;
    const int sourceY = source->yDisplayPosition;
    const int targetX = target->xDisplayPosition;
    const int targetY = target->yDisplayPosition;
    ItemStack* sourceSnapshot = sourceStack->copy();
    ItemStack* targetSnapshot = targetStack != nullptr ? targetStack->copy() : nullptr;
    const int sourceCount = sourceSnapshot->stackSize;
    const int targetCount = targetSnapshot != nullptr ? targetSnapshot->stackSize : 0;

    InventoryPlayer* inventory = mc->thePlayer->inventory;
    handleMouseClick(source, source->slotNumber, 0, false);
    handleMouseClick(target, target->slotNumber, 0, false);
    if (inventory->getItemStack() != nullptr)
    {
        handleMouseClick(source, source->slotNumber, 0, false);
    }

    if (sameItem)
    {
        ItemStack* result = target->getStack();
        if (result != nullptr && sameTouchStack(result, sourceSnapshot))
        {
            const int moved = result->stackSize - targetCount;
            if (moved > 0)
            {
                startTouchTransition(target, sourceSnapshot, moved, sourceX, sourceY);
            }
        }
    }
    else
    {
        ItemStack* targetResult = target->getStack();
        if (targetResult != nullptr && sameTouchStack(targetResult, sourceSnapshot))
        {
            startTouchTransition(target, sourceSnapshot, sourceCount, sourceX, sourceY);
        }
        if (targetSnapshot != nullptr)
        {
            ItemStack* sourceResult = source->getStack();
            if (sourceResult != nullptr && sameTouchStack(sourceResult, targetSnapshot))
            {
                startTouchTransition(source, targetSnapshot, targetCount, targetX, targetY);
            }
        }
    }

    delete sourceSnapshot;
    delete targetSnapshot;
    clearTouchSelection();
}

void GuiContainer::executeTouchSplit(Slot* target)
{
    Slot* source = touchSelectedSlot;
    if (source == nullptr || target == nullptr || source == target || !source->getHasStack() || !target->isEnabled())
    {
        clearTouchSelection();
        return;
    }

    if (isCreativeCatalogSlot(source) || isCreativeCatalogSlot(target))
    {
        clearTouchSelection();
        return;
    }

    ItemStack* sourceStack = source->getStack();
    const int total = sourceStack->stackSize;
    const int count = touchSplitCount;
    if (count < 1 || count >= total)
    {
        clearTouchSelection();
        return;
    }

    ItemStack* targetStack = target->getStack();
    bool canSplit = target->isItemValid(sourceStack);
    if (canSplit && targetStack == nullptr)
    {
        canSplit = count <= target->getSlotStackLimit();
    }
    else if (canSplit)
    {
        canSplit = sameTouchStack(targetStack, sourceStack);
        if (canSplit)
        {
            canSplit = targetStack->stackSize + count <= touchMergeLimit(target, targetStack);
        }
    }

    if (!canSplit)
    {
        clearTouchSelection();
        return;
    }

    const int sourceX = source->xDisplayPosition;
    const int sourceY = source->yDisplayPosition;
    const int targetBefore = targetStack != nullptr ? targetStack->stackSize : 0;
    ItemStack* sourceSnapshot = sourceStack->copy();
    InventoryPlayer* inventory = mc->thePlayer->inventory;
    handleMouseClick(source, source->slotNumber, -(count + 2), false);
    handleMouseClick(target, target->slotNumber, 0, false);
    if (inventory->getItemStack() != nullptr)
    {
        // Merge any remainder back into the source instead of swapping it.
        handleMouseClick(source, source->slotNumber, 0, false);
    }

    ItemStack* targetResult = target->getStack();
    if (targetResult != nullptr)
    {
        const int moved = targetResult->stackSize - targetBefore;
        if (moved > 0)
        {
            startTouchTransition(target, sourceSnapshot, moved, sourceX, sourceY);
        }
    }
    delete sourceSnapshot;
    clearTouchSelection();
}

bool GuiContainer::collectTouchStacks(Slot* selected)
{
    if (selected == nullptr || !selected->isEnabled())
    {
        return false;
    }
    ItemStack* selectedStack = selected->getStack();
    if (selectedStack == nullptr || !selected->isItemValid(selectedStack))
    {
        return false;
    }

    const int limit = touchMergeLimit(selected, selectedStack);
    if (selectedStack->stackSize >= limit)
    {
        return false;
    }

    ItemStack* templateStack = selectedStack->copy();
    const int initialCount = selectedStack->stackSize;
    bool merged = false;
    int firstFromX = 0;
    int firstFromY = 0;

    for (Slot* donor : inventorySlots->inventorySlots)
    {
        ItemStack* currentSelected = selected->getStack();
        if (currentSelected == nullptr || currentSelected->stackSize >= limit)
        {
            break;
        }
        if (donor == nullptr || donor == selected || !donor->isEnabled() || !donor->getHasStack())
        {
            continue;
        }
        // Catalog entries and result slots are not player-owned stacks.
        if (isCreativeCatalogSlot(donor))
        {
            continue;
        }
        ItemStack* donorStack = donor->getStack();
        if (donorStack == nullptr || !donor->isItemValid(donorStack) || !sameTouchStack(currentSelected, donorStack))
        {
            continue;
        }

        const int before = currentSelected->stackSize;
        const int donorX = donor->xDisplayPosition;
        const int donorY = donor->yDisplayPosition;
        handleMouseClick(donor, donor->slotNumber, 0, false);
        InventoryPlayer* inventory = mc->thePlayer->inventory;
        if (inventory->getItemStack() == nullptr)
        {
            continue;
        }
        handleMouseClick(selected, selected->slotNumber, 0, false);
        if (inventory->getItemStack() != nullptr)
        {
            // Return the donor's overflow to its original slot.
            handleMouseClick(donor, donor->slotNumber, 0, false);
            if (inventory->getItemStack() != nullptr)
            {
                break;
            }
        }

        ItemStack* after = selected->getStack();
        if (after != nullptr && after->stackSize > before)
        {
            if (!merged)
            {
                firstFromX = donorX;
                firstFromY = donorY;
            }
            merged = true;
        }
    }

    if (merged)
    {
        ItemStack* after = selected->getStack();
        const int moved = after != nullptr ? after->stackSize - initialCount : 0;
        if (moved > 0)
        {
            startTouchTransition(selected, templateStack, moved, firstFromX, firstFromY);
        }
    }
    delete templateStack;
    return merged;
}

Slot* GuiContainer::findTouchHotbarTarget(Slot* source, ItemStack* stack) const
{
    if (source == nullptr || stack == nullptr || mc == nullptr || mc->thePlayer == nullptr || mc->thePlayer->inventory == nullptr)
    {
        return nullptr;
    }
    InventoryPlayer* inventory = mc->thePlayer->inventory;
    if (source->inventory == inventory && source->getSlotIndex() >= 0 && source->getSlotIndex() < 9)
    {
        return nullptr;
    }

    Slot* empty = nullptr;
    for (Slot* slot : inventorySlots->inventorySlots)
    {
        if (slot == nullptr || slot == source || slot->inventory != inventory || slot->getSlotIndex() < 0 || slot->getSlotIndex() >= 9 || !slot->isEnabled())
        {
            continue;
        }
        ItemStack* targetStack = slot->getStack();
        if (targetStack == nullptr)
        {
            if (empty == nullptr)
            {
                empty = slot;
            }
            continue;
        }
        if (slot->isItemValid(stack) && sameTouchStack(targetStack, stack) &&
            targetStack->stackSize < touchMergeLimit(slot, targetStack))
        {
            return slot;
        }
    }
    return empty;
}

void GuiContainer::quickMoveTouchStack(Slot* source)
{
    if (source == nullptr || !source->getHasStack() || isCreativeCatalogSlot(source) || mc == nullptr || mc->thePlayer == nullptr || mc->thePlayer->inventory == nullptr)
    {
        return;
    }

    struct SlotCount
    {
        Slot* slot;
        int count;
    };
    std::vector<SlotCount> before;
    for (Slot* slot : inventorySlots->inventorySlots)
    {
        ItemStack* stack = slot != nullptr ? slot->getStack() : nullptr;
        before.push_back({slot, stack != nullptr ? stack->stackSize : 0});
    }

    ItemStack* sourceStack = source->getStack();
    ItemStack* sourceSnapshot = sourceStack->copy();
    const int sourceCount = sourceSnapshot->stackSize;
    const int sourceX = source->xDisplayPosition;
    const int sourceY = source->yDisplayPosition;

    handleMouseClick(source, source->slotNumber, 0, true);
    const int afterCount = source->getStack() != nullptr ? source->getStack()->stackSize : 0;
    const int sourceMoved = sourceCount - afterCount;
    int targetMoved = 0;
    Slot* target = nullptr;
    for (const SlotCount& snapshot : before)
    {
        if (snapshot.slot == nullptr || snapshot.slot == source)
        {
            continue;
        }
        ItemStack* stack = snapshot.slot->getStack();
        const int nowCount = stack != nullptr ? stack->stackSize : 0;
        const int delta = nowCount - snapshot.count;
        if (delta > 0)
        {
            targetMoved += delta;
            if (target == nullptr)
            {
                target = snapshot.slot;
            }
        }
    }
    const int moved = sourceMoved > targetMoved ? sourceMoved : targetMoved;
    if (moved > 0)
    {
        if (target != nullptr)
        {
            startTouchTransition(target, sourceSnapshot, moved, sourceX, sourceY);
        }
    }
    else
    {
        // The container's own quick-move priorities could not place the stack
        // (for example a full chest). Prefer the player's hotbar next.
        Slot* hotbar = findTouchHotbarTarget(source, sourceSnapshot);
        if (hotbar != nullptr)
        {
            InventoryPlayer* inventory = mc->thePlayer->inventory;
            handleMouseClick(source, source->slotNumber, 0, false);
            if (inventory->getItemStack() != nullptr)
            {
                handleMouseClick(hotbar, hotbar->slotNumber, 0, false);
                if (inventory->getItemStack() != nullptr)
                {
                    handleMouseClick(source, source->slotNumber, 0, false);
                }
            }
            const int fallbackAfter = source->getStack() != nullptr ? source->getStack()->stackSize : 0;
            const int fallbackMoved = sourceCount - fallbackAfter;
            if (fallbackMoved > 0)
            {
                startTouchTransition(hotbar, sourceSnapshot, fallbackMoved, sourceX, sourceY);
            }
        }
    }
    delete sourceSnapshot;
}

namespace
{
bool inventoryStillOwnsStack(InventoryPlayer* inventory, const ItemStack* stack)
{
    if (inventory == nullptr || stack == nullptr)
    {
        return false;
    }
    for (int i = 0; i < 36; i++)
    {
        if (inventory->mainInventory[i] == stack)
        {
            return true;
        }
    }
    for (int i = 0; i < 4; i++)
    {
        if (inventory->armorInventory[i] == stack)
        {
            return true;
        }
    }
    return false;
}
} // namespace

void GuiContainer::executeTouchDoubleTap(Slot* selected)
{
    if (selected == nullptr || !selected->getHasStack() || isCreativeCatalogSlot(selected) || mc == nullptr || mc->thePlayer == nullptr || mc->thePlayer->inventory == nullptr)
    {
        clearTouchSelection();
        return;
    }

    const bool creativeMenu = dynamic_cast<const GuiContainerCreative*>(this) != nullptr;
    if (creativeMenu && isPlayerHotbarSlot(selected) && mc->playerController != nullptr && mc->playerController->isInCreativeMode())
    {
        ItemStack* slotStack = selected->getStack();
        const int slotNumber = selected->slotNumber;
        releaseItemInUseBeforeDelete(slotStack);
        selected->putStack(nullptr);
        mc->playerController->func_35637_a(nullptr, (slotNumber - static_cast<int>(inventorySlots->inventorySlots.size())) + 9 + 36);

        // Only free the stack when nothing else can still reach it: another
        // slot, the cursor, the dragged/returning ghost stack or the item the player is using.
        bool stillReferenced = inventoryStillOwnsStack(mc->thePlayer->inventory, slotStack);
        if (!stillReferenced && mc->thePlayer->inventory->getItemStack() == slotStack)
        {
            stillReferenced = true;
        }
        if (!stillReferenced && (draggedStack == slotStack || returningStack == slotStack))
        {
            stillReferenced = true;
        }
        if (!stillReferenced)
        {
            for (Slot* slot : inventorySlots->inventorySlots)
            {
                if (slot != nullptr && slot->getStack() == slotStack)
                {
                    stillReferenced = true;
                    break;
                }
            }
        }
        if (slotStack != nullptr && !stillReferenced)
        {
            // The HUD keeps a raw pointer to the held stack for its name hint.
            if (mc->ingameGUI != nullptr)
            {
                mc->ingameGUI->forgetItemStack(slotStack);
            }
            delete slotStack;
        }
        if (mc->gameSettings != nullptr && mc->gameSettings->vibration)
        {
            RevisionEngine::platform::AppPlatform::get().vibrate(24);
        }
        clearTouchSelection();
        return;
    }

    ItemStack* stack = selected->getStack();
    bool merged = false;
    if (stack != nullptr && selected->isItemValid(stack) &&
        stack->stackSize < touchMergeLimit(selected, stack))
    {
        merged = collectTouchStacks(selected);
    }
    if (!merged)
    {
        quickMoveTouchStack(selected);
    }
    clearTouchSelection();
}

void GuiContainer::startTouchTransition(Slot* destination, ItemStack* sourceStack, int count, int fromX, int fromY)
{
    if (destination == nullptr || sourceStack == nullptr || count <= 0)
    {
        return;
    }
    ItemStack* ghost = sourceStack->copy();
    if (ghost == nullptr)
    {
        return;
    }
    ghost->stackSize = count;
    TouchTransition transition;
    transition.stack = ghost;
    transition.fromX = fromX;
    transition.fromY = fromY;
    transition.toX = destination->xDisplayPosition;
    transition.toY = destination->yDisplayPosition;
    transition.startMs = currentTimeMillis();
    touchTransitions.push_back(transition);
}

void GuiContainer::drawTouchTransitions()
{
    if (touchTransitions.empty())
    {
        return;
    }
    const long long now = currentTimeMillis();
    glEnable(3042);
    glBlendFunc(770, 771);
    for (auto it = touchTransitions.begin(); it != touchTransitions.end();)
    {
        TouchTransition& transition = *it;
        const long long elapsed = now - transition.startMs;
        if (transition.stack == nullptr || elapsed >= TouchTransitionMillis)
        {
            delete transition.stack;
            it = touchTransitions.erase(it);
            continue;
        }

        const float progress = static_cast<float>(elapsed) / static_cast<float>(TouchTransitionMillis);
        const float eased = smoothStep(progress);
        const float x = static_cast<float>(transition.fromX) + static_cast<float>(transition.toX - transition.fromX) * eased;
        const float y = static_cast<float>(transition.fromY) + static_cast<float>(transition.toY - transition.fromY) * eased;
        const float scale = 0.82f + 0.18f * eased;

        glPushMatrix();
        glTranslatef(x + 8.0f, y + 8.0f, 0.0f);
        glScalef(scale, scale, 1.0f);
        glTranslatef(-(x + 8.0f), -(y + 8.0f), 0.0f);
        drawItemStack(transition.stack, static_cast<int>(std::lround(x)),
            static_cast<int>(std::lround(y)), "");
        glPopMatrix();
        ++it;
    }
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void GuiContainer::clearTouchTransitions()
{
    for (TouchTransition& transition : touchTransitions)
    {
        delete transition.stack;
    }
    touchTransitions.clear();
}

bool GuiContainer::hasActiveTouchTransition() const
{
    const long long now = currentTimeMillis();
    for (const TouchTransition& transition : touchTransitions)
    {
        if (transition.stack != nullptr && now - transition.startMs < TouchTransitionMillis)
        {
            return true;
        }
    }
    return false;
}

void GuiContainer::drawTouchSelectionBackground()
{
    if (touchSelectedSlot == nullptr)
    {
        return;
    }
    const int x = touchSelectedSlot->xDisplayPosition;
    const int y = touchSelectedSlot->yDisplayPosition;

    // The fill belongs behind every label, item glyph and block model.
    glDisable(2896);
    glDisable(2929);
    glEnable(3042);
    glBlendFunc(770, 771);
    drawGradientRect(x, y, x + 16, y + 16, 0x80ffffff, 0x80ffffff);
    glEnable(3042);
    glBlendFunc(770, 771);
    glEnable(2896);
    glEnable(2929);
}

void GuiContainer::drawTouchSelectionOutline()
{
    if (touchSelectedSlot == nullptr)
    {
        return;
    }
    const int x = touchSelectedSlot->xDisplayPosition;
    const int y = touchSelectedSlot->yDisplayPosition;

    glDisable(2896);
    glDisable(2929);
    glEnable(3042);
    glBlendFunc(770, 771);

    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/gui.png"));
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    const float oldZ = zLevel;
    zLevel = 200.0f;
    // The selection sprite is a 24x24 frame. The HUD crops its final two rows
    // to fit the 22-pixel bar, but a container slot has room for them.
    drawTexturedModalRect(x - 4, y - 4, 0, 22, 24, 24);
    zLevel = oldZ;
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    glEnable(2896);
    glEnable(2929);
}

void GuiContainer::drawTouchTooltip()
{
    if (touchSplitMode)
    {
        return;
    }
    const float alpha = touchTooltipAlpha();
    if (alpha <= 0.0f)
    {
        touchTooltipLines.clear();
        return;
    }
    if (touchTooltipLines.empty())
    {
        return;
    }

    int textWidth = 0;
    for (const std::string& line : touchTooltipLines)
    {
        const int lineWidth = fontRenderer->getStringWidth(line);
        if (lineWidth > textWidth)
        {
            textWidth = lineWidth;
        }
    }

    const int localRight = width - guiLeft;
    const int localBottom = height - guiTop;
    const int screenCenterX = width / 2 - guiLeft;
    const int boxWidth = textWidth + 6;
    const int boxHeight = 15 + (static_cast<int>(touchTooltipLines.size()) - 1) * 10;
    int boxTop = localBottom - 10 - boxHeight;
    if (boxTop < 2)
    {
        boxTop = 2;
    }
    int boxLeft = screenCenterX - boxWidth / 2;
    if (boxLeft < 2)
    {
        boxLeft = 2;
    }
    if (boxLeft + boxWidth > localRight - 2)
    {
        boxLeft = localRight - 2 - boxWidth;
    }
    if (boxLeft < 2)
    {
        boxLeft = 2;
    }

    // drawHoveringText treats its x/y as a cursor anchor:
    // the box starts at x + 9 and the text baseline at y - 12.
    drawHoveringText(touchTooltipLines, boxLeft - 9, boxTop + 16, fontRenderer, alpha);
}

void GuiContainer::drawTouchSplitTooltip()
{
    if (!touchSplitMode || touchSelectedSlot == nullptr)
    {
        return;
    }
    ItemStack* stack = touchSelectedSlot->getStack();
    if (stack == nullptr)
    {
        return;
    }

    const std::string text = std::to_string(touchSplitCount) + "/" + std::to_string(stack->stackSize);
    const int textWidth = fontRenderer->getStringWidth(text);
    int boxTop = touchSelectedSlot->yDisplayPosition - 22;
    if (boxTop < 2)
    {
        boxTop = 2;
    }
    const int centerX = touchSelectedSlot->xDisplayPosition + 8;
    const int x = centerX - textWidth / 2 - 12;
    drawHoveringText({text}, x, boxTop + 16, fontRenderer);
}

bool GuiContainer::isCloseButtonHit(int mouseX, int mouseY) const
{
    if (!touchUi())
    {
        return false;
    }
    const int localX = mouseX - guiLeft;
    const int localY = mouseY - guiTop;
    const int left = xSize - CloseButtonLeftInset;
    return localX >= left && localX < left + 14 && localY >= 2 && localY < 16;
}

bool GuiContainer::isCreativeCatalogSlot(Slot* slot) const
{
    const GuiContainerCreative* creative = dynamic_cast<const GuiContainerCreative*>(this);
    return creative != nullptr && slot != nullptr && slot->inventory == static_cast<IInventory*>(GuiContainerCreative::getInventory());
}

bool GuiContainer::isPlayerHotbarSlot(Slot* slot) const
{
    if (slot == nullptr || mc == nullptr || mc->thePlayer == nullptr || mc->thePlayer->inventory == nullptr)
    {
        return false;
    }
    return slot->inventory == mc->thePlayer->inventory &&
        slot->getSlotIndex() >= 0 && slot->getSlotIndex() < 9;
}

void GuiContainer::drawCloseButton(int mouseX, int mouseY)
{
    if (!touchUi())
    {
        return;
    }
    const int left = xSize - CloseButtonLeftInset;
    const int top = 2;
    const bool hovered = isCloseButtonHit(mouseX, mouseY);
    const int textWidth = fontRenderer->getStringWidth("x");

    glDisable(2896);
    glDisable(2929);
    glEnable(3042);
    glBlendFunc(770, 771);
    fontRenderer->drawString("x", left + (14 - textWidth) / 2, top + 3, hovered ? 0xffff80 : 0x404040);
    glDisable(3042);
    glEnable(2896);
    glEnable(2929);
}

void GuiContainer::initGui()
{
    GuiScreen::initGui();
    REV11_LOG_DEBUG("Container screen: %s\n", typeid(*this).name());
    mc->thePlayer->craftingInventory = inventorySlots;
    guiLeft = (width - xSize) / 2;
    guiTop = (height - ySize) / 2;
    if (!initialMouseGuardArmed)
    {
        initialMouseGuardArmed = true;
        for (int button = 0; button < 3; button++)
        {
            if (mc->isMouseButtonDown(button))
            {
                suppressedMouseButtons |= 1 << button;
            }
        }
    }
}

void GuiContainer::drawDefaultBackground()
{
    GuiScreen::drawDefaultBackground();
}

void GuiContainer::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    if (touchUi())
    {
        // The source stack can change under the selection (crafting result,
        // external inventory update). Never keep drawing a stale selection.
        if (touchSelectedSlot != nullptr && !touchSelectedSlot->getHasStack())
        {
            clearTouchSelection();
        }
        touchLastX = mouseX;
        updateTouchHold();
    }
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

    // The selection fill is a background layer: it must sit behind the
    // container's labels, item glyphs, block models and item counts.
    // The outline is drawn later, above all slot content.
    if (touchUi() && touchSelectedSlot != nullptr)
    {
        drawTouchSelectionBackground();
    }

    glEnable(32826);
    theSlot = nullptr;

    // Set lightmap to bright so slot items render at full brightness
    int lightU = 240;
    int lightV = 240;
    OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, static_cast<float>(lightU), static_cast<float>(lightV));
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

        if (!touchUi() &&
            isPointInRegion(slot1->xDisplayPosition, slot1->yDisplayPosition, 16, 16, mouseX, mouseY))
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

    drawTouchTransitions();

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

    if (touchUi() && touchSelectedSlot != nullptr)
    {
        drawTouchSelectionOutline();
    }

    glDisable(2896);
    glDisable(2929);

    // tooltip (inside matrix, zLevel=300)
    if (touchUi())
    {
        drawTouchTooltip();
        drawTouchSplitTooltip();
    }
    else if (inventoryplayer->getItemStack() == nullptr && theSlot != nullptr && theSlot->getHasStack())
    {
        renderTooltip(mouseX, mouseY);
    }
    drawCloseButton(mouseX, mouseY);

    // The virtual controller pointer is drawn by EntityRenderer after this
    // screen finishes, so it is above the tooltip and shared by every screen.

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
    if (mouseButton >= 0 && mouseButton < 3 &&
        (suppressedMouseButtons & (1 << mouseButton)) != 0)
    {
        return;
    }
    if (mouseButton == 0 && isCloseButtonHit(mouseX, mouseY))
    {
        // Touch buttons act on release, so holding the X and sliding off
        // cancels the close instead of dismissing the screen immediately.
        if (touchUi())
        {
            touchClosePressed = true;
        }
        else
        {
            playMenuClickSound(mc);
            mc->displayGuiScreen(nullptr);
        }
        return;
    }
    const bool controllerPointer = mc != nullptr && mc->isControllerPointerClick();
    if (touchUi() && !controllerPointer && mouseButton == 0)
    {
        touchPointerDown = true;
    }
    GuiScreen::mouseClicked(mouseX, mouseY, mouseButton);

    if (touchUi() && !controllerPointer)
    {
        if (mouseButton == 0)
        {
            handleTouchTap(mouseX, mouseY);
        }
        return;
    }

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

        if (j1 != -1)
        {
            bool flag1 = j1 != -999 && (getModifiers() & 1);
            handleMouseClick(slot, j1, mouseButton, flag1);
        }
    }
}

bool GuiContainer::controllerSlotClick(int mouseX, int mouseY, int button, bool quick)
{
    if (inventorySlots == nullptr || mc == nullptr || mc->thePlayer == nullptr)
    {
        return false;
    }
    Slot* slot = getSlotAtPosition(mouseX, mouseY);
    if (slot == nullptr || !slot->isEnabled())
    {
        return false;
    }
    if (quick)
    {
        if (!slot->getHasStack())
        {
            return false;
        }
        quickMoveTouchStack(slot);
        return true;
    }
    handleMouseClick(slot, slot->slotNumber, button, false);
    return true;
}

bool GuiContainer::isControllerHoldingItem() const
{
    if (touchSelectedSlot != nullptr)
    {
        return true;
    }
    return mc != nullptr && mc->thePlayer != nullptr && mc->thePlayer->inventory != nullptr &&
        mc->thePlayer->inventory->getItemStack() != nullptr;
}

void GuiContainer::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    if (touchClosePressed)
    {
        touchClosePressed = false;
        if (button == 0 && isCloseButtonHit(mouseX, mouseY))
        {
            playMenuClickSound(mc);
            mc->displayGuiScreen(nullptr);
        }
        return;
    }
    if (button >= 0 && button < 3 &&
        (suppressedMouseButtons & (1 << button)) != 0)
    {
        // The opening press is over; do not also deliver its release to the
        // container or to a screen button.
        suppressedMouseButtons &= ~(1 << button);
        if (touchUi() && button == 0)
        {
            touchPointerDown = false;
        }
        return;
    }
    if (touchUi() && button == 0)
    {
        touchPointerDown = false;
    }
    // Screen buttons still use the base press/release path. Touch slot
    // selection is committed on down, so its release has no slot work to do.
    if (selectedButton != nullptr)
    {
        GuiScreen::mouseMovedOrUp(mouseX, mouseY, button);
        return;
    }
    if (mc != nullptr && mc->isControllerPointerClick())
    {
        touchPointerDown = false;
        return;
    }
    if (touchUi())
    {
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
    if (clickedButton >= 0 && clickedButton < 3 &&
        (suppressedMouseButtons & (1 << clickedButton)) != 0)
    {
        return;
    }
    if (touchUi())
    {
        touchLastX = mouseX;
        if (touchPointerDown)
        {
            updateTouchHold();
            updateTouchSplitFromPointer(mouseX);
        }
        return;
    }

    Slot* slot = getSlotAtPosition(mouseX, mouseY);
    ItemStack* itemstack = mc->thePlayer->inventory->getItemStack();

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
    touchSelectedSlot = nullptr;
    touchPointerDown = false;
    touchSplitMode = false;
    touchSplitCount = 0;
    touchLastTapSlot = nullptr;
    touchLastTapTimeMs = 0;
    clearTouchTransitions();
    touchTooltipLines.clear();
    touchTooltipTargetVisible = false;
    touchTooltipFadeFrom = 0.0f;
    if (mc->thePlayer != nullptr && inventorySlots != nullptr)
    {
        inventorySlots->onCraftGuiClosed(mc->thePlayer);
        mc->playerController->func_20086_a(inventorySlots->windowId, mc->thePlayer);
        mc->thePlayer->craftingInventory = mc->thePlayer->inventorySlots;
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
    std::vector<std::string> textLines = tooltipLinesFor(itemstack);
    if (textLines.empty())
    {
        return;
    }

    drawHoveringText(textLines, mouseX - guiLeft, mouseY - guiTop, fontRenderer);
}

void GuiContainer::drawHoveringText(const std::vector<std::string>& textLines, int x, int y, FontRenderer* font, float alpha)
{
    if (textLines.empty() || alpha <= 0.0f)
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

    // Painter's order only: keep the depth test out of the tooltip so the text
    // drawn after the background can never be occluded by it.
    const bool depthWasEnabled = glIsEnabled(2929) != 0;
    glDisable(2929);
    glDisable(2896);

    float f = zLevel;
    zLevel = 300.0f;
    itemRender.zLevel = 300.0f;

    int j1 = colorWithAlpha(-267386864, alpha);
    drawGradientRect(k - 3, l - 4, k + i + 3, l - 3, j1, j1);
    drawGradientRect(k - 3, l + i1 + 3, k + i + 3, l + i1 + 4, j1, j1);
    drawGradientRect(k - 3, l - 3, k + i + 3, l + i1 + 3, j1, j1);
    drawGradientRect(k - 4, l - 3, k - 3, l + i1 + 3, j1, j1);
    drawGradientRect(k + i + 3, l - 3, k + i + 4, l + i1 + 3, j1, j1);

    int l1 = colorWithAlpha(1347420415, alpha);
    int j2 = (l1 & 0xfefefe) >> 1 | l1 & 0xff000000;
    drawGradientRect(k - 3, (l - 3) + 1, (k - 3) + 1, (l + i1 + 3) - 1, l1, j2);
    drawGradientRect(k + i + 2, (l - 3) + 1, k + i + 3, (l + i1 + 3) - 1, l1, j2);
    drawGradientRect(k - 3, l - 3, k + i + 3, (l - 3) + 1, l1, l1);
    drawGradientRect(k - 3, l + i1 + 2, k + i + 3, l + i1 + 3, j2, j2);

    int k1 = colorWithAlpha(-1, alpha);
    glEnable(3042);
    glBlendFunc(770, 771);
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
    if (depthWasEnabled)
    {
        glEnable(2929);
    }
}

} // namespace RevisionEngine

