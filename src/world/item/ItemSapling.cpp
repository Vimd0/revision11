#include "world/item/ItemSapling.h"

#include "world/level/block/Block.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

ItemSapling::ItemSapling(int i) : ItemBlock(i)
{
    setMaxDamage(0);
    setHasSubtypes(true);
}

int ItemSapling::getMetadata(int i)
{
    return i;
}

int ItemSapling::getIconFromDamage(int i)
{
    return Block::sapling->getBlockTextureFromSideAndMetadata(0, i);
}

std::string ItemSapling::getItemNameIS(ItemStack* itemstack)
{
    static const char* const woodNames[] = {"oak", "spruce", "birch", "jungle"};
    int i = itemstack->getItemDamage();
    if (i >= 0 && i < 4)
    {
        return ItemBlock::getItemNameIS(itemstack) + "." + woodNames[i];
    }
    return ItemBlock::getItemNameIS(itemstack);
}

} // namespace RevisionEngine
