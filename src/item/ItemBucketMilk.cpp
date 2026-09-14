#include "item/ItemBucketMilk.h"

#include "entity/EntityPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "world/World.h"

namespace RevisionEngine
{

ItemBucketMilk::ItemBucketMilk(int i) : Item(i)
{
    setMaxStackSize(1);
}

int ItemBucketMilk::getMaxItemUseDuration(ItemStack* itemstack)
{
    (void)itemstack;
    return 32;
}

EnumAction ItemBucketMilk::getItemUseAction(ItemStack* itemstack)
{
    (void)itemstack;
    return EnumAction::drink;
}

ItemStack* ItemBucketMilk::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    (void)world;
    entityplayer->setItemInUse(itemstack, getMaxItemUseDuration(itemstack));
    return itemstack;
}

ItemStack* ItemBucketMilk::onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    itemstack->stackSize--;
    if (!world->multiplayerWorld)
    {
        entityplayer->func_40112_aN();
    }
    if (itemstack->stackSize <= 0)
    {
        return new ItemStack(Item::bucketEmpty);
    }
    else
    {
        return itemstack;
    }
}

} // namespace RevisionEngine
