#include "world/inventory/SlotFurnace.h"

#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/EntityXPOrb.h"
#include "world/item/crafting/FurnaceRecipes.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

namespace RevisionEngine
{

namespace
{

util::Random mathRandom;

} // namespace

SlotFurnace::SlotFurnace(EntityPlayer* player, IInventory* inventory, int index, int x, int y) : Slot(inventory, index, x, y), thePlayer(player), field_75228_b(0)
{
}

bool SlotFurnace::isItemValid(ItemStack* itemstack)
{
    (void)itemstack;
    return false;
}

ItemStack* SlotFurnace::decrStackSize(int i)
{
    if (getHasStack())
    {
        const int j = i < getStack()->stackSize ? i : getStack()->stackSize;
        field_75228_b += j;
    }
    return Slot::decrStackSize(i);
}

// smelting iron and cooking fish.
void SlotFurnace::onPickupFromSlot(ItemStack* itemstack)
{
    onCrafting(itemstack);
    Slot::onPickupFromSlot(itemstack);
}

void SlotFurnace::onCrafting(ItemStack* itemstack, int i)
{
    field_75228_b += i;
    onCrafting(itemstack);
}

void SlotFurnace::onCrafting(ItemStack* itemstack)
{
    if (itemstack == nullptr)
    {
        return;
    }

    itemstack->onCrafting(thePlayer->worldObj, thePlayer, field_75228_b);

    if (!BetaContent::isBetaWorld(thePlayer->worldObj) && !PocketContent::isPocketWorld(thePlayer->worldObj) && !thePlayer->worldObj->multiplayerWorld)
    {
        int i = field_75228_b;
        const float f = FurnaceRecipes::smelting()->getExperience(itemstack->itemID);

        if (f == 0.0f)
        {
            i = 0;
        }
        else if (f < 1.0f)
        {
            int j = util::MathHelper::floor_float(static_cast<float>(i) * f);

            if (j < util::MathHelper::ceiling_float_int(static_cast<float>(i) * f) && mathRandom.nextFloat() < static_cast<float>(i) * f - static_cast<float>(j))
            {
                j++;
            }

            i = j;
        }

        while (i > 0)
        {
            const int k = EntityXPOrb::getXPSplit(i);
            i -= k;
            thePlayer->worldObj->spawnEntityInWorld(new EntityXPOrb(thePlayer->worldObj, thePlayer->posX, thePlayer->posY + 0.5, thePlayer->posZ + 0.5, k));
        }
    }

    field_75228_b = 0;

    // Achievement triggers
    if (itemstack->getItem()->shiftedIndex == Item::ingotIron->shiftedIndex)
    {
        thePlayer->addStat(static_cast<StatBase*>(AchievementList::acquireIron), 1);
    }

    if (itemstack->getItem()->shiftedIndex == Item::fishCooked->shiftedIndex)
    {
        thePlayer->addStat(static_cast<StatBase*>(AchievementList::cookFish), 1);
    }
}

} // namespace RevisionEngine
