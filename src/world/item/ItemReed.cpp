#include "world/item/ItemReed.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemReed::ItemReed(int i, Block* block) : Item(i), spawnID(block->blockID)
{
}

bool ItemReed::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    int i1 = world->getBlockId(i, j, k);
    if (i1 == Block::snow->blockID)
    {
        l = 0;
    }
    else if (i1 != Block::vine->blockID)
    {
        if (l == 0)
        {
            j--;
        }
        if (l == 1)
        {
            j++;
        }
        if (l == 2)
        {
            k--;
        }
        if (l == 3)
        {
            k++;
        }
        if (l == 4)
        {
            i--;
        }
        if (l == 5)
        {
            i++;
        }
    }
    if (!entityplayer->canPlayerEdit(i, j, k))
    {
        return false;
    }
    if (itemstack->stackSize == 0)
    {
        return false;
    }
    if (world->canBlockBePlacedAt(spawnID, i, j, k, false, l))
    {
        Block* block = Block::blocksList[static_cast<std::size_t>(spawnID)];
        if (world->setBlockWithNotify(i, j, k, spawnID))
        {
            if (world->getBlockId(i, j, k) == spawnID)
            {
                Block::blocksList[static_cast<std::size_t>(spawnID)]->onBlockPlaced(world, i, j, k, l);
                Block::blocksList[static_cast<std::size_t>(spawnID)]->onBlockPlacedBy(world, i, j, k, entityplayer);
            }
            world->playSoundEffect(static_cast<double>(i) + 0.5, static_cast<double>(j) + 0.5, static_cast<double>(k) + 0.5, block->stepSound->stepSoundDir2(), (block->stepSound->getVolume() + 1.0f) / 2.0f, block->stepSound->getPitch() * 0.8f);
            itemstack->stackSize--;
        }
    }
    return true;
}

} // namespace RevisionEngine
