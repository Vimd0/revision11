#include "item/ItemSoup.h"

#include "entity/EntityPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "world/World.h"

namespace RevisionEngine
{

ItemSoup::ItemSoup(int i, int j) : ItemFood(i, j, false)
{
    setMaxStackSize(1);
}

ItemStack* ItemSoup::onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    ItemFood::onFoodEaten(itemstack, world, entityplayer);
    return new ItemStack(Item::bowlEmpty);
}

} // namespace RevisionEngine
