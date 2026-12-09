#include "world/item/ItemAppleGold.h"

#include "world/item/ItemStack.h"

namespace RevisionEngine
{

ItemAppleGold::ItemAppleGold(int i, int j, float f, bool flag) : ItemFood(i, j, f, flag)
{
}

bool ItemAppleGold::hasEffect(ItemStack* itemstack)
{
    (void)itemstack;
    return true;
}

EnumRarity ItemAppleGold::getRarity(ItemStack* itemstack)
{
    (void)itemstack;
    return EnumRarity::epic;
}

} // namespace RevisionEngine
