#include "item/ItemCloth.h"

#include "block/Block.h"
#include "block/BlockCloth.h"
#include "item/ItemDye.h"
#include "item/ItemStack.h"

namespace RevisionEngine
{

ItemCloth::ItemCloth(int i) : ItemBlock(i)
{
    setMaxDamage(0);
    setHasSubtypes(true);
}

int ItemCloth::getIconFromDamage(int i)
{
    return Block::cloth->getBlockTextureFromSideAndMetadata(2, BlockCloth::getBlockFromDye(i));
}

int ItemCloth::getMetadata(int i)
{
    return i;
}

std::string ItemCloth::getItemNameIS(ItemStack* itemstack)
{
    return ItemBlock::getItemName() + "." + ItemDye::dyeColorNames[static_cast<std::size_t>(BlockCloth::getBlockFromDye(itemstack->getItemDamage()))];
}

} // namespace RevisionEngine
