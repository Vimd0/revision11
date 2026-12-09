#include "world/entity/player/InventoryPlayer.h"

#include "world/level/block/Block.h"
#include "world/entity/Entity.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemArmor.h"
#include "world/item/ItemStack.h"
#include "world/item/Item.h"
#include "world/level/material/Material.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

#include <string>

namespace RevisionEngine
{

InventoryPlayer::InventoryPlayer(EntityPlayer* entityplayer)
{
    mainInventory[0] = nullptr;
    mainInventory[1] = nullptr;
    mainInventory[2] = nullptr;
    mainInventory[3] = nullptr;
    mainInventory[4] = nullptr;
    mainInventory[5] = nullptr;
    mainInventory[6] = nullptr;
    mainInventory[7] = nullptr;
    mainInventory[8] = nullptr;
    mainInventory[9] = nullptr;
    mainInventory[10] = nullptr;
    mainInventory[11] = nullptr;
    mainInventory[12] = nullptr;
    mainInventory[13] = nullptr;
    mainInventory[14] = nullptr;
    mainInventory[15] = nullptr;
    mainInventory[16] = nullptr;
    mainInventory[17] = nullptr;
    mainInventory[18] = nullptr;
    mainInventory[19] = nullptr;
    mainInventory[20] = nullptr;
    mainInventory[21] = nullptr;
    mainInventory[22] = nullptr;
    mainInventory[23] = nullptr;
    mainInventory[24] = nullptr;
    mainInventory[25] = nullptr;
    mainInventory[26] = nullptr;
    mainInventory[27] = nullptr;
    mainInventory[28] = nullptr;
    mainInventory[29] = nullptr;
    mainInventory[30] = nullptr;
    mainInventory[31] = nullptr;
    mainInventory[32] = nullptr;
    mainInventory[33] = nullptr;
    mainInventory[34] = nullptr;
    mainInventory[35] = nullptr;
    armorInventory[0] = nullptr;
    armorInventory[1] = nullptr;
    armorInventory[2] = nullptr;
    armorInventory[3] = nullptr;
    currentItem = 0;
    itemStack = nullptr;
    inventoryChanged = false;
    player = entityplayer;
}

ItemStack* InventoryPlayer::getCurrentItem()
{
    if (currentItem < 9 && currentItem >= 0)
    {
        return mainInventory[currentItem];
    }
    else
    {
        return nullptr;
    }
}

int InventoryPlayer::getInventorySlotContainItem(int i)
{
    for (int j = 0; j < 36; j++)
    {
        if (mainInventory[j] != nullptr && mainInventory[j]->itemID == i)
        {
            return j;
        }
    }
    return -1;
}

int InventoryPlayer::getInventorySlotContainItemAndDamage(int i, int j)
{
    for (int k = 0; k < 36; k++)
    {
        if (mainInventory[k] != nullptr && mainInventory[k]->itemID == i && mainInventory[k]->getItemDamage() == j)
        {
            return k;
        }
    }
    return -1;
}

int InventoryPlayer::storeItemStack(ItemStack* itemstack)
{
    for (int i = 0; i < 36; i++)
    {
        if (mainInventory[i] != nullptr && mainInventory[i]->itemID == itemstack->itemID && mainInventory[i]->isStackable() && mainInventory[i]->stackSize < mainInventory[i]->getMaxStackSize() && mainInventory[i]->stackSize < getInventoryStackLimit() && (!mainInventory[i]->getHasSubtypes() || mainInventory[i]->getItemDamage() == itemstack->getItemDamage()) && ItemStack::func_46154_a(mainInventory[i], itemstack))
        {
            return i;
        }
    }
    return -1;
}

int InventoryPlayer::getFirstEmptyStack()
{
    for (int i = 0; i < 36; i++)
    {
        if (mainInventory[i] == nullptr)
        {
            return i;
        }
    }
    return -1;
}

void InventoryPlayer::setCurrentItem(int i, int j, bool flag, bool flag1)
{
    int k = -1;
    if (flag)
    {
        k = getInventorySlotContainItemAndDamage(i, j);
    }
    else
    {
        k = getInventorySlotContainItem(i);
    }
    if (k >= 0 && k < 9)
    {
        currentItem = k;
        return;
    }
    if (flag1 && Item::itemsList[i] != nullptr)
    {
        if (k >= 9)
        {
            ItemStack* picked = mainInventory[k];
            mainInventory[k] = mainInventory[currentItem];
            mainInventory[currentItem] = picked;
        }
        else
        {
            mainInventory[currentItem] = new ItemStack(i, 1, j);
        }
        onInventoryChanged();
    }
}

void InventoryPlayer::changeCurrentItem(int i)
{
    if (i > 0)
    {
        i = 1;
    }
    if (i < 0)
    {
        i = -1;
    }
    for (currentItem -= i; currentItem < 0; currentItem += 9)
{
    }
    for (; currentItem >= 9; currentItem -= 9)
    {
    }
}

int InventoryPlayer::storePartialItemStack(ItemStack* itemstack)
{
    int i = itemstack->itemID;
    int j = itemstack->stackSize;
    if (itemstack->getMaxStackSize() == 1)
    {
        int k = getFirstEmptyStack();
        if (k < 0)
        {
            return j;
        }
        if (mainInventory[k] == nullptr)
        {
            mainInventory[k] = ItemStack::copyItemStack(itemstack);
        }
        return 0;
    }
    int l = storeItemStack(itemstack);
    if (l < 0)
    {
        l = getFirstEmptyStack();
    }
    if (l < 0)
    {
        return j;
    }
    if (mainInventory[l] == nullptr)
    {
        mainInventory[l] = new ItemStack(i, 0, itemstack->getItemDamage());
        if (itemstack->hasTagCompound())
        {
            mainInventory[l]->setTagCompound(static_cast<nbt::NBTTagCompound*>(itemstack->getTagCompound()->cloneTag()));
        }
    }
    int i1 = j;
    if (i1 > mainInventory[l]->getMaxStackSize() - mainInventory[l]->stackSize)
    {
        i1 = mainInventory[l]->getMaxStackSize() - mainInventory[l]->stackSize;
    }
    if (i1 > getInventoryStackLimit() - mainInventory[l]->stackSize)
    {
        i1 = getInventoryStackLimit() - mainInventory[l]->stackSize;
    }
    if (i1 == 0)
    {
        return j;
    }
    else
    {
        j -= i1;
        mainInventory[l]->stackSize += i1;
        mainInventory[l]->animationsToGo = 5;
        return j;
    }
}

void InventoryPlayer::decrementAnimations()
{
    for (int i = 0; i < 36; i++)
    {
        if (mainInventory[i] != nullptr)
        {
            mainInventory[i]->updateAnimation(player->worldObj, player, i, currentItem == i);
        }
    }
}

bool InventoryPlayer::consumeInventoryItem(int i)
{
    int j = getInventorySlotContainItem(i);
    if (j < 0)
    {
        return false;
    }
    if (--mainInventory[j]->stackSize <= 0)
    {
        mainInventory[j] = nullptr;
    }
    return true;
}

bool InventoryPlayer::hasItem(int i)
{
    int j = getInventorySlotContainItem(i);
    return j >= 0;
}

bool InventoryPlayer::addItemStackToInventory(ItemStack* itemstack)
{
    if (BetaContent::isCurrentWorldBeta() && !BetaContent::isAllowedStack(itemstack))
    {
        return false;
    }
    if (PocketContent::isCurrentWorldPocket() && !PocketContent::isAllowedStack(itemstack))
    {
        return false;
    }
    if (!itemstack->isItemDamaged())
    {
        int i;
        do
        {
            i = itemstack->stackSize;
            itemstack->stackSize = storePartialItemStack(itemstack);
        } while (itemstack->stackSize > 0 && itemstack->stackSize < i);
        if (itemstack->stackSize == i && player->capabilities->depleteBuckets)
        {
            itemstack->stackSize = 0;
            return true;
        }
        else
        {
            return itemstack->stackSize < i;
        }
    }
    int j = getFirstEmptyStack();
    if (j >= 0)
    {
        mainInventory[j] = ItemStack::copyItemStack(itemstack);
        mainInventory[j]->animationsToGo = 5;
        itemstack->stackSize = 0;
        return true;
    }
    if (player->capabilities->depleteBuckets)
    {
        itemstack->stackSize = 0;
        return true;
    }
    else
    {
        return false;
    }
}

ItemStack* InventoryPlayer::decrStackSize(int i, int j)
{
    ItemStack** aitemstack = mainInventory;
    if (i >= 36)
    {
        aitemstack = armorInventory;
        i -= 36;
    }
    if (aitemstack[i] != nullptr)
    {
        if (aitemstack[i]->stackSize <= j)
        {
            ItemStack* itemstack = aitemstack[i];
            aitemstack[i] = nullptr;
            return itemstack;
        }
        ItemStack* itemstack1 = aitemstack[i]->splitStack(j);
        if (aitemstack[i]->stackSize == 0)
        {
            aitemstack[i] = nullptr;
        }
        return itemstack1;
    }
    else
    {
        return nullptr;
    }
}

void InventoryPlayer::setInventorySlotContents(int i, ItemStack* itemstack)
{
    ItemStack** aitemstack = mainInventory;
    if (i >= 36)
    {
        i -= 36;
        aitemstack = armorInventory;
    }
    aitemstack[i] = itemstack;
}

float InventoryPlayer::getStrVsBlock(Block* block)
{
    float f = 1.0f;
    if (mainInventory[currentItem] != nullptr)
    {
        f *= mainInventory[currentItem]->getStrVsBlock(block);
    }
    return f;
}

nbt::NBTTagList* InventoryPlayer::writeToNBT(nbt::NBTTagList* nbttaglist)
{
    for (int i = 0; i < 36; i++)
    {
        if (mainInventory[i] != nullptr)
        {
            nbt::NBTTagCompound* nbttagcompound = new nbt::NBTTagCompound();
            nbttagcompound->setByte("Slot", static_cast<std::int8_t>(i));
            mainInventory[i]->writeToNBT(nbttagcompound);
            nbttaglist->setTag(nbttagcompound);
        }
    }
    for (int j = 0; j < 4; j++)
    {
        if (armorInventory[j] != nullptr)
        {
            nbt::NBTTagCompound* nbttagcompound1 = new nbt::NBTTagCompound();
            nbttagcompound1->setByte("Slot", static_cast<std::int8_t>(j + 100));
            armorInventory[j]->writeToNBT(nbttagcompound1);
            nbttaglist->setTag(nbttagcompound1);
        }
    }
    return nbttaglist;
}

void InventoryPlayer::readFromNBT(nbt::NBTTagList* nbttaglist)
{
    mainInventory[0] = nullptr;
    mainInventory[1] = nullptr;
    mainInventory[2] = nullptr;
    mainInventory[3] = nullptr;
    mainInventory[4] = nullptr;
    mainInventory[5] = nullptr;
    mainInventory[6] = nullptr;
    mainInventory[7] = nullptr;
    mainInventory[8] = nullptr;
    mainInventory[9] = nullptr;
    mainInventory[10] = nullptr;
    mainInventory[11] = nullptr;
    mainInventory[12] = nullptr;
    mainInventory[13] = nullptr;
    mainInventory[14] = nullptr;
    mainInventory[15] = nullptr;
    mainInventory[16] = nullptr;
    mainInventory[17] = nullptr;
    mainInventory[18] = nullptr;
    mainInventory[19] = nullptr;
    mainInventory[20] = nullptr;
    mainInventory[21] = nullptr;
    mainInventory[22] = nullptr;
    mainInventory[23] = nullptr;
    mainInventory[24] = nullptr;
    mainInventory[25] = nullptr;
    mainInventory[26] = nullptr;
    mainInventory[27] = nullptr;
    mainInventory[28] = nullptr;
    mainInventory[29] = nullptr;
    mainInventory[30] = nullptr;
    mainInventory[31] = nullptr;
    mainInventory[32] = nullptr;
    mainInventory[33] = nullptr;
    mainInventory[34] = nullptr;
    mainInventory[35] = nullptr;
    armorInventory[0] = nullptr;
    armorInventory[1] = nullptr;
    armorInventory[2] = nullptr;
    armorInventory[3] = nullptr;
    for (int i = 0; i < nbttaglist->tagCount(); i++)
    {
        nbt::NBTTagCompound* nbttagcompound = static_cast<nbt::NBTTagCompound*>(nbttaglist->tagAt(i));
        int j = nbttagcompound->getByte("Slot") & 0xff;
        ItemStack* itemstack = ItemStack::loadItemStackFromNBT(nbttagcompound);
        if (itemstack == nullptr)
        {
            continue;
        }
        if (j >= 0 && j < 36)
        {
            mainInventory[j] = itemstack;
        }
        if (j >= 100 && j < 4 + 100)
        {
            armorInventory[j - 100] = itemstack;
        }
    }
}

int InventoryPlayer::getSizeInventory()
{
    return 36 + 4;
}

ItemStack* InventoryPlayer::getStackInSlot(int i)
{
    ItemStack** aitemstack = mainInventory;
    if (i >= 36)
    {
        i -= 36;
        aitemstack = armorInventory;
    }
    return aitemstack[i];
}

std::string InventoryPlayer::getInvName()
{
    return "Inventory";
}

int InventoryPlayer::getInventoryStackLimit()
{
    return 64;
}

int InventoryPlayer::getDamageVsEntity(Entity* entity)
{
    ItemStack* itemstack = getStackInSlot(currentItem);
    if (itemstack != nullptr)
    {
        return itemstack->getDamageVsEntity(entity);
    }
    else
    {
        return 1;
    }
}

bool InventoryPlayer::canHarvestBlock(Block* block)
{
    if (block->blockMaterial->getIsHarvestable())
    {
        return true;
    }
    ItemStack* itemstack = getStackInSlot(currentItem);
    if (itemstack != nullptr)
    {
        return itemstack->canHarvestBlock(block);
    }
    else
    {
        return false;
    }
}

ItemStack* InventoryPlayer::armorItemInSlot(int i)
{
    return armorInventory[i];
}

int InventoryPlayer::getTotalArmorValue()
{
    int i = 0;
    for (int j = 0; j < 4; j++)
    {
        if (armorInventory[j] != nullptr && dynamic_cast<ItemArmor*>(armorInventory[j]->getItem()) != nullptr)
        {
            int k = static_cast<ItemArmor*>(armorInventory[j]->getItem())->damageReduceAmount;
            i += k;
        }
    }
    return i;
}

void InventoryPlayer::damageArmor(int i)
{
    i /= 4;
    if (i < 1)
    {
        i = 1;
    }
    for (int j = 0; j < 4; j++)
    {
        if (armorInventory[j] == nullptr || dynamic_cast<ItemArmor*>(armorInventory[j]->getItem()) == nullptr)
        {
            continue;
        }
        armorInventory[j]->damageItem(i, player);
        if (armorInventory[j]->stackSize == 0)
        {
            armorInventory[j]->onItemDestroyedByUse(player);
            armorInventory[j] = nullptr;
        }
    }
}

void InventoryPlayer::onInventoryChanged()
{
    inventoryChanged = true;
}

ItemStack* InventoryPlayer::getItemStack()
{
    return itemStack;
}

void InventoryPlayer::setItemStack(ItemStack* itemstack)
{
    itemStack = itemstack;
    player->onItemStackChanged(itemstack);
}

bool InventoryPlayer::isUseableByPlayer(EntityPlayer* entityplayer)
{
    if (player->isDead)
    {
        return false;
    }
    return entityplayer->getDistanceSqToEntity(player) <= 64.0;
}

bool InventoryPlayer::hasItemStack(ItemStack* itemstack)
{
    for (int i = 0; i < 4; i++)
    {
        if (armorInventory[i] != nullptr && armorInventory[i]->isStackEqual(itemstack))
        {
            return true;
        }
    }
    for (int j = 0; j < 36; j++)
    {
        if (mainInventory[j] != nullptr && mainInventory[j]->isStackEqual(itemstack))
        {
            return true;
        }
    }
    return false;
}

void InventoryPlayer::openChest()
{
}

void InventoryPlayer::closeChest()
{
}

void InventoryPlayer::dropAllItems()
{
    for (int i = 0; i < 36; i++)
    {
        if (mainInventory[i] != nullptr)
        {
            player->dropPlayerItemWithRandomChoice(mainInventory[i], true);
            mainInventory[i] = nullptr;
        }
    }
    for (int j = 0; j < 4; j++)
    {
        if (armorInventory[j] != nullptr)
        {
            player->dropPlayerItemWithRandomChoice(armorInventory[j], true);
            armorInventory[j] = nullptr;
        }
    }
}

void InventoryPlayer::copyInventory(InventoryPlayer* inventoryplayer)
{
    for (int i = 0; i < 36; i++)
    {
        mainInventory[i] = ItemStack::copyItemStack(inventoryplayer->mainInventory[i]);
    }
    for (int j = 0; j < 4; j++)
    {
        armorInventory[j] = ItemStack::copyItemStack(inventoryplayer->armorInventory[j]);
    }
}

} // namespace RevisionEngine
