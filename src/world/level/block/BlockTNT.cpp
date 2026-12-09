#include "world/level/block/BlockTNT.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/item/EntityTNTPrimed.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockTNT::BlockTNT(int i, int j) : Block(i, j, Material::tnt)
{
}

int BlockTNT::getBlockTextureFromSide(int i)
{
    if (i == 0)
    {
        return blockIndexInTexture + 2;
    }
    if (i == 1)
    {
        return blockIndexInTexture + 1;
    }
    else
    {
        return blockIndexInTexture;
    }
}

void BlockTNT::onBlockAdded(World* world, int i, int j, int k)
{
    Block::onBlockAdded(world, i, j, k);
    if (world->isBlockIndirectlyGettingPowered(i, j, k))
    {
        onBlockDestroyedByPlayer(world, i, j, k, 1);
        world->setBlockWithNotify(i, j, k, 0);
    }
}

void BlockTNT::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    if (l > 0 && Block::blocksList[l]->canProvidePower() && world->isBlockIndirectlyGettingPowered(i, j, k))
    {
        onBlockDestroyedByPlayer(world, i, j, k, 1);
        world->setBlockWithNotify(i, j, k, 0);
    }
}

int BlockTNT::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

void BlockTNT::onBlockDestroyedByExplosion(World* world, int i, int j, int k)
{
    EntityTNTPrimed* entitytntprimed = new EntityTNTPrimed(world, (float)i + 0.5f, (float)j + 0.5f, (float)k + 0.5f);
    entitytntprimed->fuse = world->rand->nextInt(entitytntprimed->fuse / 4) + entitytntprimed->fuse / 8;
    world->spawnEntityInWorld(entitytntprimed);
}

void BlockTNT::onBlockDestroyedByPlayer(World* world, int i, int j, int k, int l)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    if ((l & 1) == 0)
    {
        dropBlockAsItem_do(world, i, j, k, new ItemStack(Block::tnt->blockID, 1, 0));
    }
    else
    {
        EntityTNTPrimed* entitytntprimed = new EntityTNTPrimed(world, (float)i + 0.5f, (float)j + 0.5f, (float)k + 0.5f);
        world->spawnEntityInWorld(entitytntprimed);
        world->playSoundAtEntity(entitytntprimed, "random.fuse", 1.0f, 1.0f);
    }
}

void BlockTNT::onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (entityplayer->getCurrentEquippedItem() != nullptr && entityplayer->getCurrentEquippedItem()->itemID == Item::flintAndSteel->shiftedIndex)
    {
        world->setBlockMetadata(i, j, k, 1);
    }
    Block::onBlockClicked(world, i, j, k, entityplayer);
}

ItemStack* BlockTNT::createStackedBlock(int i)
{
    (void)i;
    return nullptr;
}

} // namespace RevisionEngine
