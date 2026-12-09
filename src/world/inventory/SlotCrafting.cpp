#include "world/inventory/SlotCrafting.h"

#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/inventory/IInventory.h"
#include "world/inventory/InventoryCrafting.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

SlotCrafting::SlotCrafting(EntityPlayer* entityplayer, InventoryCrafting* craftMatrix, IInventory* craftResult, int i, int j, int k) : Slot(craftResult, i, j, k), thePlayer(entityplayer), craftMatrix(craftMatrix), amountCrafted(0)
{
}

bool SlotCrafting::isItemValid(ItemStack* itemstack)
{
    (void)itemstack;
    return false;
}

// handles container items (e.g. empty bucket when crafting cake).
void SlotCrafting::onPickupFromSlot(ItemStack* itemstack)
{
    if (itemstack == nullptr)
    {
        return;
    }

    itemstack->onCrafting(thePlayer->worldObj, thePlayer);

    int id = itemstack->itemID;

    // Achievement triggers
    if (id == Block::workbench->blockID)
    {
        thePlayer->triggerAchievement(static_cast<StatBase*>(AchievementList::buildWorkBench));
    }
    else if (id == Item::pickaxeWood->shiftedIndex)
    {
        thePlayer->triggerAchievement(static_cast<StatBase*>(AchievementList::buildPickaxe));
    }
    else if (id == Block::stoneOvenIdle->blockID)
    {
        thePlayer->triggerAchievement(static_cast<StatBase*>(AchievementList::buildFurnace));
    }
    else if (id == Item::hoeWood->shiftedIndex)
    {
        thePlayer->triggerAchievement(static_cast<StatBase*>(AchievementList::buildHoe));
    }
    else if (id == Item::bread->shiftedIndex)
    {
        thePlayer->triggerAchievement(static_cast<StatBase*>(AchievementList::makeBread));
    }
    else if (id == Item::cake->shiftedIndex)
    {
        thePlayer->triggerAchievement(static_cast<StatBase*>(AchievementList::bakeCake));
    }
    else if (id == Item::pickaxeStone->shiftedIndex)
    {
        thePlayer->triggerAchievement(static_cast<StatBase*>(AchievementList::buildBetterPickaxe));
    }
    else if (id == Item::swordWood->shiftedIndex)
    {
        thePlayer->triggerAchievement(static_cast<StatBase*>(AchievementList::buildSword));
    }
    else if (id == Block::enchantmentTable->blockID)
    {
        thePlayer->triggerAchievement(static_cast<StatBase*>(AchievementList::enchantments));
    }
    else if (id == Block::bookShelf->blockID)
    {
        thePlayer->triggerAchievement(static_cast<StatBase*>(AchievementList::bookcase));
    }

    // Decrement crafting grid and handle container items (e.g. empty bucket)
    for (int i = 0; i < craftMatrix->getSizeInventory(); i++)
    {
        ItemStack* itemstack1 = craftMatrix->getStackInSlot(i);
        if (itemstack1 == nullptr)
        {
            continue;
        }
        craftMatrix->decrStackSize(i, 1);
        if (itemstack1->getItem()->hasContainerItem())
        {
            ItemStack* itemstack2 = new ItemStack(itemstack1->getItem()->getContainerItem());
            if (itemstack1->getItem()->func_46059_i(itemstack1) &&
                thePlayer->inventory->addItemStackToInventory(itemstack2))
            {
                continue;
            }
            if (craftMatrix->getStackInSlot(i) == nullptr)
            {
                craftMatrix->setInventorySlotContents(i, itemstack2);
            }
            else
            {
                thePlayer->dropPlayerItemWithRandomChoice(itemstack2, false);
            }
        }
    }

    amountCrafted++;
    if (amountCrafted >= 64)
    {
        amountCrafted = 64;
    }
}

} // namespace RevisionEngine

