#include "world/level/block/entity/TileEntityBrewingStand.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemPotion.h"
#include "world/item/ItemStack.h"
#include "world/item/potion/PotionHelper.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"

namespace
{

// Result of matching a brewing ingredient.
struct EffectMatch
{
    bool jEmpty;  // == (list == null)
    bool kEmpty;  // == (list1 == null)
    bool equal;   // == list.equals(list1)
};

EffectMatch matchEffects(int j, int k)
{
    std::vector<RevisionEngine::PotionEffect> lj = RevisionEngine::Item::potion->getEffectNamesFromDamage(j);
    std::vector<RevisionEngine::PotionEffect> lk = RevisionEngine::Item::potion->getEffectNamesFromDamage(k);
    EffectMatch match;
    match.jEmpty = lj.empty();
    match.kEmpty = lk.empty();
    match.equal = lj.size() == lk.size();
    for (std::size_t idx = 0; match.equal && idx < lj.size(); idx++)
    {
        if (!lj[idx].equals(lk[idx]))
        {
            match.equal = false;
        }
    }
    return match;
}

bool noChangeCanBrew(int j, int k, const EffectMatch& m)
{
    return (j > 0 && m.jEmpty && m.kEmpty) || (!m.jEmpty && (m.equal || m.kEmpty)) || j == k;
}

bool noChangeBrew(int j, int k, const EffectMatch& m)
{
    (void)j;
    (void)k;
    return (j > 0 && m.jEmpty && m.kEmpty) || (!m.jEmpty && (m.equal || m.kEmpty));
}

} // namespace

namespace RevisionEngine
{

TileEntityBrewingStand::TileEntityBrewingStand() : brewingItemStacks{nullptr}, brewTime(0), filledSlots(0), ingredientID(0)
{
}

std::string TileEntityBrewingStand::getInvName()
{
    return "Brewing Stand";
}

void TileEntityBrewingStand::onInventoryChanged()
{
    TileEntity::onInventoryChanged();
}

int TileEntityBrewingStand::getSizeInventory()
{
    return 4;
}

ItemStack* TileEntityBrewingStand::getStackInSlot(int i)
{
    if (i >= 0 && i < 4)
    {
        return brewingItemStacks[i];
    }
    return nullptr;
}

ItemStack* TileEntityBrewingStand::decrStackSize(int i, int j)
{
    (void)j;
    if (i >= 0 && i < 4)
    {
        ItemStack* itemstack = brewingItemStacks[i];
        brewingItemStacks[i] = nullptr;
        return itemstack;
    }
    return nullptr;
}

void TileEntityBrewingStand::setInventorySlotContents(int i, ItemStack* itemstack)
{
    if (i >= 0 && i < 4)
    {
        brewingItemStacks[i] = itemstack;
    }
}

int TileEntityBrewingStand::getInventoryStackLimit()
{
    return 1;
}

int TileEntityBrewingStand::getBrewTime()
{
    return brewTime;
}

void TileEntityBrewingStand::setBrewTime(int i)
{
    brewTime = i;
}

int TileEntityBrewingStand::getFilledSlots()
{
    int i = 0;
    for (int j = 0; j < 3; j++)
    {
        if (brewingItemStacks[j] != nullptr)
        {
            i |= 1 << j;
        }
    }
    return i;
}

void TileEntityBrewingStand::updateEntity()
{
    if (brewTime > 0)
    {
        brewTime--;
        if (brewTime == 0)
        {
            brewPotions();
            onInventoryChanged();
        }
        else if (!canBrew())
        {
            brewTime = 0;
            onInventoryChanged();
        }
        else if (ingredientID != brewingItemStacks[3]->itemID)
        {
            brewTime = 0;
            onInventoryChanged();
        }
    }
    else if (canBrew())
    {
        brewTime = 400;
        ingredientID = brewingItemStacks[3]->itemID;
    }

    int i = getFilledSlots();
    if (i != filledSlots)
    {
        filledSlots = i;
        worldObj->setBlockMetadataWithNotify(xCoord, yCoord, zCoord, i);
    }
    TileEntity::updateEntity();
}

bool TileEntityBrewingStand::canBrew()
{
    if (brewingItemStacks[3] == nullptr || brewingItemStacks[3]->stackSize <= 0)
    {
        return false;
    }

    ItemStack* itemstack = brewingItemStacks[3];
    if (!Item::itemsList[itemstack->itemID]->isValidBrewingIngredient())
    {
        return false;
    }

    bool flag = false;
    for (int i = 0; i < 3; i++)
    {
        if (brewingItemStacks[i] == nullptr ||
            brewingItemStacks[i]->itemID != Item::potion->shiftedIndex)
        {
            continue;
        }

        int j = brewingItemStacks[i]->getItemDamage();
        int k = getPotionResult(j, itemstack);

        if (!ItemPotion::isSplash(j) && ItemPotion::isSplash(k))
        {
            flag = true;
            break;
        }

        if (noChangeCanBrew(j, k, matchEffects(j, k)))
        {
            continue;
        }
        flag = true;
        break;
    }

    return flag;
}

void TileEntityBrewingStand::brewPotions()
{
    if (!canBrew())
    {
        return;
    }

    ItemStack* itemstack = brewingItemStacks[3];
    for (int i = 0; i < 3; i++)
    {
        if (brewingItemStacks[i] == nullptr ||
            brewingItemStacks[i]->itemID != Item::potion->shiftedIndex)
        {
            continue;
        }

        int j = brewingItemStacks[i]->getItemDamage();
        int k = getPotionResult(j, itemstack);

        if (noChangeBrew(j, k, matchEffects(j, k)))
        {
            if (!ItemPotion::isSplash(j) && ItemPotion::isSplash(k))
            {
                brewingItemStacks[i]->setItemDamage(k);
            }
            continue;
        }
        if (j != k)
        {
            brewingItemStacks[i]->setItemDamage(k);
        }
    }

    if (Item::itemsList[itemstack->itemID]->hasContainerItem())
    {
        brewingItemStacks[3] =
            new ItemStack(Item::itemsList[itemstack->itemID]->getContainerItem());
    }
    else
    {
        brewingItemStacks[3]->stackSize--;
        if (brewingItemStacks[3]->stackSize <= 0)
        {
            brewingItemStacks[3] = nullptr;
        }
    }
}

int TileEntityBrewingStand::getPotionResult(int i, ItemStack* itemstack)
{
    if (itemstack == nullptr)
    {
        return i;
    }
    if (Item::itemsList[itemstack->itemID]->isValidBrewingIngredient())
    {
        return PotionHelper::brewPotionData(
            i, Item::itemsList[itemstack->itemID]->getPotionModifier());
    }
    return i;
}

void TileEntityBrewingStand::readFromNBT(
    RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    TileEntity::readFromNBT(nbttagcompound);
    RevisionEngine::nbt::NBTTagList* nbttaglist = nbttagcompound->getTagList("Items");
    brewingItemStacks[0] = nullptr;
    brewingItemStacks[1] = nullptr;
    brewingItemStacks[2] = nullptr;
    brewingItemStacks[3] = nullptr;

    for (int i = 0; i < nbttaglist->tagCount(); i++)
    {
        RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = static_cast<RevisionEngine::nbt::NBTTagCompound*>(nbttaglist->tagAt(i));
        std::int8_t byte0 = nbttagcompound1->getByte("Slot");
        if (byte0 >= 0 && byte0 < 4)
        {
            brewingItemStacks[byte0] =
                ItemStack::loadItemStackFromNBT(nbttagcompound1);
        }
    }

    brewTime = nbttagcompound->getShort("BrewTime");
}

void TileEntityBrewingStand::writeToNBT(
    RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "Cauldron");
    TileEntity::writeToNBT(nbttagcompound);
    nbttagcompound->setShort("BrewTime", static_cast<short>(brewTime));
    RevisionEngine::nbt::NBTTagList* nbttaglist = new RevisionEngine::nbt::NBTTagList();

    for (int i = 0; i < 4; i++)
    {
        if (brewingItemStacks[i] != nullptr)
        {
            RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = new RevisionEngine::nbt::NBTTagCompound();
            nbttagcompound1->setByte("Slot", static_cast<std::int8_t>(i));
            brewingItemStacks[i]->writeToNBT(nbttagcompound1);
            nbttaglist->setTag(nbttagcompound1);
        }
    }

    nbttagcompound->setTag("Items", nbttaglist);
}

bool TileEntityBrewingStand::isUseableByPlayer(EntityPlayer* entityplayer)
{
    if (worldObj->getBlockTileEntity(xCoord, yCoord, zCoord) != this)
    {
        return false;
    }
    return entityplayer->getDistanceSq(
        static_cast<double>(xCoord) + 0.5,
        static_cast<double>(yCoord) + 0.5,
        static_cast<double>(zCoord) + 0.5) <= 64.0;
}

void TileEntityBrewingStand::openChest()
{
}

void TileEntityBrewingStand::closeChest()
{
}

} // namespace RevisionEngine
