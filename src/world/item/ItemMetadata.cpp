#include "world/item/ItemMetadata.h"

#include "world/level/block/Block.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

ItemMetadata::ItemMetadata(int i, Block* block) : ItemBlock(i)
{
    field_35437_a = block;
    setMaxDamage(0);
    setHasSubtypes(true);
}

int ItemMetadata::getIconFromDamage(int i)
{
    return field_35437_a->getBlockTextureFromSideAndMetadata(2, i);
}

int ItemMetadata::getMetadata(int i)
{
    return i;
}

ItemMetadata* ItemMetadata::setBlockNames(const std::vector<std::string>& as)
{
    blockNames = as;
    return this;
}

std::string ItemMetadata::getItemNameIS(ItemStack* itemstack)
{
    if (blockNames.empty())
    {
        return ItemBlock::getItemNameIS(itemstack);
    }
    int i = itemstack->getItemDamage();
    if (i >= 0 && i < static_cast<int>(blockNames.size()))
    {
        return ItemBlock::getItemNameIS(itemstack) + "." + blockNames[static_cast<std::size_t>(i)];
    }
    return ItemBlock::getItemNameIS(itemstack);
}

} // namespace RevisionEngine
