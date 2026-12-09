#include "world/level/block/entity/TileEntityFurnace.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/block/BlockFurnace.h"
#include "world/item/crafting/FurnaceRecipes.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"

namespace RevisionEngine
{

TileEntityFurnace::TileEntityFurnace() : furnaceItemStacks{nullptr}, furnaceBurnTime(0), currentItemBurnTime(0), furnaceCookTime(0)
{
}

int TileEntityFurnace::getSizeInventory()
{
    return 3;
}

ItemStack* TileEntityFurnace::getStackInSlot(int i)
{
    return furnaceItemStacks[i];
}

ItemStack* TileEntityFurnace::decrStackSize(int i, int j)
{
    if (furnaceItemStacks[i] != nullptr)
    {
        if (furnaceItemStacks[i]->stackSize <= j)
        {
            ItemStack* itemstack = furnaceItemStacks[i];
            furnaceItemStacks[i] = nullptr;
            return itemstack;
        }
        ItemStack* itemstack1 = furnaceItemStacks[i]->splitStack(j);
        if (furnaceItemStacks[i]->stackSize == 0)
        {
            furnaceItemStacks[i] = nullptr;
        }
        return itemstack1;
    }
    else
    {
        return nullptr;
    }
}

void TileEntityFurnace::setInventorySlotContents(int i, ItemStack* itemstack)
{
    furnaceItemStacks[i] = itemstack;
    if (itemstack != nullptr && itemstack->stackSize > getInventoryStackLimit())
    {
        itemstack->stackSize = getInventoryStackLimit();
    }
}

std::string TileEntityFurnace::getInvName()
{
    return "Furnace";
}

void TileEntityFurnace::onInventoryChanged()
{
    TileEntity::onInventoryChanged();
}

int TileEntityFurnace::getInventoryStackLimit()
{
    return 64;
}

int TileEntityFurnace::getCookProgressScaled(int i)
{
    return (furnaceCookTime * i) / 200;
}

int TileEntityFurnace::getBurnTimeRemainingScaled(int i)
{
    if (currentItemBurnTime == 0)
    {
        currentItemBurnTime = 200;
    }
    return (furnaceBurnTime * i) / currentItemBurnTime;
}

bool TileEntityFurnace::isBurning()
{
    return furnaceBurnTime > 0;
}

void TileEntityFurnace::updateEntity()
{
    bool flag = furnaceBurnTime > 0;
    bool flag1 = false;

    if (furnaceBurnTime > 0)
    {
        furnaceBurnTime--;
    }

    if (!worldObj->multiplayerWorld)
    {
        if (furnaceBurnTime == 0 && canSmelt())
        {
            currentItemBurnTime = furnaceBurnTime = getItemBurnTime(furnaceItemStacks[1]);

            if (furnaceBurnTime > 0)
            {
                flag1 = true;
                if (furnaceItemStacks[1] != nullptr)
                {
                    furnaceItemStacks[1]->stackSize--;
                    if (furnaceItemStacks[1]->stackSize == 0)
                    {
                        furnaceItemStacks[1] = nullptr;
                    }
                }
            }
        }

        if (isBurning() && canSmelt())
        {
            furnaceCookTime++;
            if (furnaceCookTime == 200)
            {
                furnaceCookTime = 0;
                smeltItem();
                flag1 = true;
            }
        }
        else
        {
            furnaceCookTime = 0;
        }

        if (flag != (furnaceBurnTime > 0))
        {
            flag1 = true;
            BlockFurnace::updateFurnaceBlockState(furnaceBurnTime > 0, worldObj, xCoord, yCoord, zCoord);
        }
    }

    if (flag1)
    {
        onInventoryChanged();
    }
}

bool TileEntityFurnace::canSmelt()
{
    if (furnaceItemStacks[0] == nullptr)
    {
        return false;
    }

    ItemStack* itemstack = FurnaceRecipes::smelting()->getSmeltingResult(furnaceItemStacks[0]->getItem()->shiftedIndex);
    if (itemstack == nullptr)
    {
        return false;
    }
    if (furnaceItemStacks[2] == nullptr)
    {
        return true;
    }
    if (!furnaceItemStacks[2]->isItemEqual(itemstack))
    {
        return false;
    }
    if (furnaceItemStacks[2]->stackSize < getInventoryStackLimit() && furnaceItemStacks[2]->stackSize < furnaceItemStacks[2]->getMaxStackSize())
    {
        return true;
    }
    return furnaceItemStacks[2]->stackSize < itemstack->getMaxStackSize();
}

void TileEntityFurnace::smeltItem()
{
    if (!canSmelt())
    {
        return;
    }

    ItemStack* itemstack = FurnaceRecipes::smelting()->getSmeltingResult(furnaceItemStacks[0]->getItem()->shiftedIndex);

    if (furnaceItemStacks[2] == nullptr)
    {
        furnaceItemStacks[2] = itemstack->copy();
    }
    else if (furnaceItemStacks[2]->itemID == itemstack->itemID)
    {
        furnaceItemStacks[2]->stackSize++;
    }

    furnaceItemStacks[0]->stackSize--;
    if (furnaceItemStacks[0]->stackSize <= 0)
    {
        furnaceItemStacks[0] = nullptr;
    }
}

bool TileEntityFurnace::isItemFuel(ItemStack* itemstack)
{
    return getItemBurnTime(itemstack) > 0;
}

int TileEntityFurnace::getItemBurnTime(ItemStack* itemstack)
{
    if (itemstack == nullptr)
    {
        return 0;
    }

    int i = itemstack->getItem()->shiftedIndex;

    if (i < 256 && Block::blocksList[i] != nullptr)
    {
        // Java 1.5.2: wood slabs burn for half the usual wood value.
        if (i == Block::woodSingleSlab->blockID || i == Block::woodDoubleSlab->blockID)
        {
            return 150;
        }
        if (Block::blocksList[i]->blockMaterial == Material::wood)
        {
            return 300;
        }
    }
    if (i == Item::stick->shiftedIndex)
    {
        return 100;
    }
    if (i == Item::coal->shiftedIndex)
    {
        return 1600;
    }
    if (i == Item::bucketLava->shiftedIndex)
    {
        return 20000;
    }
    if (i == Block::sapling->blockID)
    {
        return 100;
    }
    if (i != Item::blazeRod->shiftedIndex)
    {
        return 0;
    }
    return 2400;
}

void TileEntityFurnace::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    TileEntity::readFromNBT(nbttagcompound);
    RevisionEngine::nbt::NBTTagList* nbttaglist = nbttagcompound->getTagList("Items");
    furnaceItemStacks[0] = nullptr;
    furnaceItemStacks[1] = nullptr;
    furnaceItemStacks[2] = nullptr;

    for (int i = 0; i < nbttaglist->tagCount(); i++)
    {
        RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 =
            static_cast<RevisionEngine::nbt::NBTTagCompound*>(nbttaglist->tagAt(i));
        std::int8_t byte0 = nbttagcompound1->getByte("Slot");
        if (byte0 >= 0 && byte0 < 3)
        {
            furnaceItemStacks[byte0] = ItemStack::loadItemStackFromNBT(nbttagcompound1);
        }
    }

    furnaceBurnTime = nbttagcompound->getShort("BurnTime");
    furnaceCookTime = nbttagcompound->getShort("CookTime");
    currentItemBurnTime = getItemBurnTime(furnaceItemStacks[1]);
}

void TileEntityFurnace::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "Furnace");
    TileEntity::writeToNBT(nbttagcompound);
    nbttagcompound->setShort("BurnTime", static_cast<short>(furnaceBurnTime));
    nbttagcompound->setShort("CookTime", static_cast<short>(furnaceCookTime));
    RevisionEngine::nbt::NBTTagList* nbttaglist = new RevisionEngine::nbt::NBTTagList();

    for (int i = 0; i < 3; i++)
    {
        if (furnaceItemStacks[i] != nullptr)
        {
            RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = new RevisionEngine::nbt::NBTTagCompound();
            nbttagcompound1->setByte("Slot", static_cast<std::int8_t>(i));
            furnaceItemStacks[i]->writeToNBT(nbttagcompound1);
            nbttaglist->setTag(nbttagcompound1);
        }
    }

    nbttagcompound->setTag("Items", nbttaglist);
}

bool TileEntityFurnace::isUseableByPlayer(EntityPlayer* entityplayer)
{
    if (worldObj->getBlockTileEntity(xCoord, yCoord, zCoord) != this)
    {
        return false;
    }
    return entityplayer->getDistanceSq(static_cast<double>(xCoord) + 0.5, static_cast<double>(yCoord) + 0.5, static_cast<double>(zCoord) + 0.5) <= 64.0;
}

void TileEntityFurnace::openChest()
{
}

void TileEntityFurnace::closeChest()
{
}

} // namespace RevisionEngine
