#include "world/item/ItemBlock.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/block/StepSound.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

namespace RevisionEngine
{

ItemBlock::ItemBlock(int i) : Item(i)
{
    blockID = i + 256;
    setIconIndex(Block::blocksList[static_cast<std::size_t>(i + 256)]->getBlockTextureFromSide(2));
}

int ItemBlock::getBlockID()
{
    return blockID;
}

int ItemBlock::getIconFromDamage(int i)
{
    (void)i;
    return Block::blocksList[static_cast<std::size_t>(blockID)]->getBlockTextureFromSide(1);
}

bool ItemBlock::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (BetaContent::isBetaWorld(world) && !BetaContent::isAllowedStack(itemstack))
    {
        return false;
    }
    if (PocketContent::isPocketWorld(world) && !PocketContent::isAllowedStack(itemstack))
    {
        return false;
    }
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
    if (itemstack->stackSize == 0)
    {
        return false;
    }
    if (!entityplayer->canPlayerEdit(i, j, k))
    {
        return false;
    }
    if (j == world->worldHeight - 1 && Block::blocksList[static_cast<std::size_t>(blockID)]->blockMaterial->isSolid())
    {
        return false;
    }
    if (world->canBlockBePlacedAt(blockID, i, j, k, false, l))
    {
        Block* block = Block::blocksList[static_cast<std::size_t>(blockID)];
        if (world->setBlockAndMetadataWithNotify(i, j, k, blockID, getMetadata(itemstack->getItemDamage())))
        {
            if (world->getBlockId(i, j, k) == blockID)
            {
                Block::blocksList[static_cast<std::size_t>(blockID)]->onBlockPlaced(world, i, j, k, l);
                Block::blocksList[static_cast<std::size_t>(blockID)]->onBlockPlacedBy(world, i, j, k, entityplayer);
            }
            world->playSoundEffect(static_cast<float>(i) + 0.5f, static_cast<float>(j) + 0.5f, static_cast<float>(k) + 0.5f, block->stepSound->stepSoundDir2(), (block->stepSound->getVolume() + 1.0f) / 2.0f, block->stepSound->getPitch() * 0.8f);
            itemstack->stackSize--;
        }
        return true;
    }
    return false;
}

std::string ItemBlock::getItemNameIS(ItemStack* itemstack)
{
    (void)itemstack;
    return Block::blocksList[static_cast<std::size_t>(blockID)]->getBlockName();
}

std::string ItemBlock::getItemName()
{
    return Block::blocksList[static_cast<std::size_t>(blockID)]->getBlockName();
}

} // namespace RevisionEngine
