#include "item/ItemSlab.h"

#include "block/Block.h"
#include "block/BlockStep.h"
#include "entity/EntityPlayer.h"
#include "item/ItemStack.h"
#include "block/StepSound.h"
#include "world/World.h"

namespace RevisionEngine
{

ItemSlab::ItemSlab(int i) : ItemBlock(i)
{
    setMaxDamage(0);
    setHasSubtypes(true);
}

int ItemSlab::getIconFromDamage(int i)
{
    return Block::stairSingle->getBlockTextureFromSideAndMetadata(2, i);
}

int ItemSlab::getMetadata(int i)
{
    return i;
}

std::string ItemSlab::getItemNameIS(ItemStack* itemstack)
{
    int i = itemstack->getItemDamage();
    if (i < 0 || i >= 6)
    {
        i = 0;
    }
    return ItemBlock::getItemName() + "." + BlockStep::blockStepTypes[i];
}

bool ItemSlab::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    // Java: if (l == 1);  (no-op statement, present in original)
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
    if (l == 1 && i1 == Block::stairSingle->blockID && j1 == itemstack->getItemDamage())
    {
        if (world->setBlockAndMetadataWithNotify(i, j, k, Block::stairDouble->blockID, j1))
        {
            world->playSoundEffect(static_cast<float>(i) + 0.5f, static_cast<float>(j) + 0.5f, static_cast<float>(k) + 0.5f, Block::stairDouble->stepSound->stepSoundDir2(), (Block::stairDouble->stepSound->getVolume() + 1.0f) / 2.0f, Block::stairDouble->stepSound->getPitch() * 0.8f);
            itemstack->stackSize--;
        }
        return true;
    }
    else
    {
        return ItemBlock::onItemUse(itemstack, entityplayer, world, i, j, k, l);
    }
}

} // namespace RevisionEngine
