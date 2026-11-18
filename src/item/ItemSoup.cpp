#include "item/ItemSoup.h"

#include "entity/EntityPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "world/World.h"
#include "world/BetaContent.h"

namespace RevisionEngine
{

ItemSoup::ItemSoup(int i, int j) : ItemFood(i, j, false)
{
    setMaxStackSize(1);
}

ItemStack* ItemSoup::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (BetaContent::isBetaWorld(world))
    {
        if (!entityplayer->canEat(false))
        {
            return itemstack;
        }
        ItemFood::onItemRightClick(itemstack, world, entityplayer);
        return new ItemStack(Item::bowlEmpty);
    }
    return ItemFood::onItemRightClick(itemstack, world, entityplayer);
}

ItemStack* ItemSoup::onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    ItemFood::onFoodEaten(itemstack, world, entityplayer);
    return new ItemStack(Item::bowlEmpty);
}

} // namespace RevisionEngine
