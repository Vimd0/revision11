#include "world/item/ItemColored.h"

#include "world/level/block/Block.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

ItemColored::ItemColored(int i, bool flag) : ItemBlock(i)
{
    blockRef = Block::blocksList[static_cast<std::size_t>(getBlockID())];
    if (flag)
    {
        setMaxDamage(0);
        setHasSubtypes(true);
    }
}

int ItemColored::getColorFromDamage(int i, int j)
{
    (void)j;
    return blockRef->getRenderColor(i);
}

int ItemColored::getIconFromDamage(int i)
{
    return blockRef->getBlockTextureFromSideAndMetadata(0, i);
}

int ItemColored::getMetadata(int i)
{
    return i;
}

ItemColored* ItemColored::setBlockNames(const std::vector<std::string>& as)
{
    blockNames = as;
    return this;
}

std::string ItemColored::getItemNameIS(ItemStack* itemstack)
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
