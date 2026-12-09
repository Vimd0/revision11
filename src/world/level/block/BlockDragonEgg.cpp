#include "world/level/block/BlockDragonEgg.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockSand.h"
#include "world/entity/item/EntityFallingSand.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockDragonEgg::BlockDragonEgg(int i, int j) : Block(i, j, Material::dragonEgg)
{
}

void BlockDragonEgg::onBlockAdded(World* world, int i, int j, int k)
{
    world->scheduleBlockUpdate(i, j, k, blockID, tickRate());
}

void BlockDragonEgg::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    world->scheduleBlockUpdate(i, j, k, blockID, tickRate());
}

void BlockDragonEgg::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    fallIfPossible(world, i, j, k);
}

void BlockDragonEgg::fallIfPossible(World* world, int i, int j, int k)
{
    int l = i;
    int i1 = j;
    int j1 = k;
    if (BlockSand::canFallBelow(world, l, i1 - 1, j1) && i1 >= 0)
    {
        int byte0 = 32;
        if (BlockSand::fallInstantly || !world->checkChunksExist(i - byte0, j - byte0, k - byte0, i + byte0, j + byte0, k + byte0))
        {
            world->setBlockWithNotify(i, j, k, 0);
            for (; BlockSand::canFallBelow(world, i, j - 1, k) && j > 0; j--)
        {
            }
            if (j > 0)
            {
                world->setBlockWithNotify(i, j, k, blockID);
            }
        }
        else
        {
            EntityFallingSand* entityfallingsand = new EntityFallingSand(world, (float)i + 0.5f, (float)j + 0.5f, (float)k + 0.5f, blockID);
            world->spawnEntityInWorld(entityfallingsand);
        }
    }
    (void)l;
    (void)i1;
    (void)j1;
}

bool BlockDragonEgg::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    (void)entityplayer;
    teleportNearby(world, i, j, k);
    return true;
}

void BlockDragonEgg::onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    (void)entityplayer;
    teleportNearby(world, i, j, k);
}

void BlockDragonEgg::teleportNearby(World* world, int i, int j, int k)
{
    if (world->getBlockId(i, j, k) != blockID)
    {
        return;
    }
    if (world->multiplayerWorld)
    {
        return;
    }
    for (int l = 0; l < 1000; l++)
    {
        int i1 = (i + world->rand->nextInt(16)) - world->rand->nextInt(16);
        int j1 = (j + world->rand->nextInt(8)) - world->rand->nextInt(8);
        int k1 = (k + world->rand->nextInt(16)) - world->rand->nextInt(16);
        if (world->getBlockId(i1, j1, k1) == 0)
        {
            world->setBlockAndMetadataWithNotify(i1, j1, k1, blockID, world->getBlockMetadata(i, j, k));
            world->setBlockWithNotify(i, j, k, 0);
            int c = 128;
            for (int l1 = 0; l1 < c; l1++)
            {
                double d = world->rand->nextDouble();
                float f = (world->rand->nextFloat() - 0.5f) * 0.2f;
                float f1 = (world->rand->nextFloat() - 0.5f) * 0.2f;
                float f2 = (world->rand->nextFloat() - 0.5f) * 0.2f;
                double d1 = (double)i1 + (double)(i - i1) * d + (world->rand->nextDouble() - 0.5) * 1.0 + 0.5;
                double d2 = ((double)j1 + (double)(j - j1) * d + world->rand->nextDouble() * 1.0) - 0.5;
                double d3 = (double)k1 + (double)(k - k1) * d + (world->rand->nextDouble() - 0.5) * 1.0 + 0.5;
                world->spawnParticle("portal", d1, d2, d3, f, f1, f2);
            }
            return;
        }
    }
}

int BlockDragonEgg::tickRate()
{
    return 3;
}

bool BlockDragonEgg::isOpaqueCube()
{
    return false;
}

bool BlockDragonEgg::renderAsNormalBlock()
{
    return false;
}

int BlockDragonEgg::getRenderType()
{
    return 27;
}

bool BlockDragonEgg::canPlaceBlockAt(World* world, int i, int j, int k)
{
    return Block::canPlaceBlockAt(world, i, j, k);
}

} // namespace RevisionEngine
