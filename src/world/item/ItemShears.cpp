#include "world/item/ItemShears.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockLeaves.h"
#include "world/level/block/BlockTallGrass.h"
#include "world/entity/EntityLiving.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

ItemShears::ItemShears(int i) : Item(i)
{
    setMaxStackSize(1);
    setMaxDamage(238);
}

bool ItemShears::onBlockDestroyed(ItemStack* itemstack, int i, int j, int k, int l, EntityLiving* entityliving)
{
    if (i == Block::leaves->blockID || i == Block::web->blockID || i == Block::tallGrass->blockID || i == Block::vine->blockID)
    {
        itemstack->damageItem(1, entityliving);
        return true;
    }
    else
    {
        return Item::onBlockDestroyed(itemstack, i, j, k, l, entityliving);
    }
}

bool ItemShears::canHarvestBlock(Block* block)
{
    return block->blockID == Block::web->blockID;
}

float ItemShears::getStrVsBlock(ItemStack* itemstack, Block* block)
{
    if (block->blockID == Block::web->blockID || block->blockID == Block::leaves->blockID)
    {
        return 15.0f;
    }
    if (block->blockID == Block::cloth->blockID)
    {
        return 5.0f;
    }
    else
    {
        return Item::getStrVsBlock(itemstack, block);
    }
}

} // namespace RevisionEngine
