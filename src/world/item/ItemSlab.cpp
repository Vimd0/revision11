#include "world/item/ItemSlab.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockStep.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/block/StepSound.h"
#include "world/phys/AxisAlignedBB.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemSlab::ItemSlab(int i, Block* halfSlab, Block* doubleSlabIn, bool fullBlock) : ItemBlock(i)
{
    theHalfSlab = halfSlab;
    doubleSlab = doubleSlabIn;
    isFullBlock = fullBlock;
    setMaxDamage(0);
    setHasSubtypes(true);
}

int ItemSlab::getIconFromDamage(int i)
{
    return theHalfSlab->getBlockTextureFromSideAndMetadata(2, i);
}

int ItemSlab::getMetadata(int i)
{
    return i;
}

static const char* const woodSlabTypes[4] = { "oak", "spruce", "birch", "jungle" };

std::string ItemSlab::getItemNameIS(ItemStack* itemstack)
{
    int i = itemstack->getItemDamage();
    if (theHalfSlab->blockID == Block::stairSingle->blockID)
    {
        if (i < 0 || i >= 6)
        {
            i = 0;
        }
        return ItemBlock::getItemName() + "." + BlockStep::blockStepTypes[static_cast<std::size_t>(i)];
    }
    if (i < 0 || i >= 4)
    {
        i = 0;
    }
    return ItemBlock::getItemName() + "." + woodSlabTypes[static_cast<std::size_t>(i)];
}

bool ItemSlab::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (isFullBlock)
    {
        return ItemBlock::onItemUse(itemstack, entityplayer, world, i, j, k, l);
    }
    if (itemstack->stackSize == 0)
    {
        return false;
    }
    if (!entityplayer->canPlayerEdit(i, j, k))
    {
        return false;
    }
    int i1 = world->getBlockId(i, j, k);
    int j1 = world->getBlockMetadata(i, j, k);
    int k1 = j1 & 7;
    bool flag = (j1 & 8) != 0;

    if ((l == 1 && !flag || l == 0 && flag) && i1 == theHalfSlab->blockID && k1 == itemstack->getItemDamage())
    {
        if (world->setBlockAndMetadataWithNotify(i, j, k, doubleSlab->blockID, k1))
        {
            world->playSoundEffect(static_cast<float>(i) + 0.5f, static_cast<float>(j) + 0.5f, static_cast<float>(k) + 0.5f, doubleSlab->stepSound->stepSoundDir2(), (doubleSlab->stepSound->getVolume() + 1.0f) / 2.0f, doubleSlab->stepSound->getPitch() * 0.8f);
            itemstack->stackSize--;
        }
        return true;
    }
    return func_77888_a(itemstack, entityplayer, world, i, j, k, l) || ItemBlock::onItemUse(itemstack, entityplayer, world, i, j, k, l);
}

bool ItemSlab::func_77888_a(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    (void)entityplayer;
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
    int i1 = world->getBlockId(i, j, k);
    int j1 = world->getBlockMetadata(i, j, k);
    int k1 = j1 & 7;
    if (i1 == theHalfSlab->blockID && k1 == itemstack->getItemDamage())
    {
        if (world->setBlockAndMetadataWithNotify(i, j, k, doubleSlab->blockID, k1))
        {
            world->playSoundEffect(static_cast<float>(i) + 0.5f, static_cast<float>(j) + 0.5f, static_cast<float>(k) + 0.5f, doubleSlab->stepSound->stepSoundDir2(), (doubleSlab->stepSound->getVolume() + 1.0f) / 2.0f, doubleSlab->stepSound->getPitch() * 0.8f);
            itemstack->stackSize--;
        }
        return true;
    }
    return false;
}

} // namespace RevisionEngine
