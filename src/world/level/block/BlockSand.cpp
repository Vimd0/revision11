#include "world/level/block/BlockSand.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/entity/item/EntityFallingSand.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

bool BlockSand::fallInstantly = false;

BlockSand::BlockSand(int i, int j) : Block(i, j, Material::sand)
{
}

void BlockSand::onBlockAdded(World* world, int i, int j, int k)
{
    world->scheduleBlockUpdate(i, j, k, blockID, tickRate());
}

void BlockSand::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    world->scheduleBlockUpdate(i, j, k, blockID, tickRate());
}

void BlockSand::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    tryToFall(world, i, j, k);
}

void BlockSand::tryToFall(World* world, int i, int j, int k)
{
    int l = i;
    int i1 = j;
    int j1 = k;
    if (canFallBelow(world, l, i1 - 1, j1) && i1 >= 0)
    {
        char byte0 = 32;
        if (fallInstantly || !world->checkChunksExist(i - byte0, j - byte0, k - byte0, i + byte0, j + byte0, k + byte0))
        {
            world->setBlockWithNotify(i, j, k, 0);
            for (; canFallBelow(world, i, j - 1, k) && j > 0; j--)
        {
            }
            if (j > 0)
            {
                world->setBlockWithNotify(i, j, k, blockID);
            }
        }
        else if (!world->multiplayerWorld)
        {
            EntityFallingSand* entityfallingsand = new EntityFallingSand(world, (float)i + 0.5f, (float)j + 0.5f, (float)k + 0.5f, blockID);
            world->spawnEntityInWorld(entityfallingsand);
        }
    }
}

int BlockSand::tickRate()
{
    return 3;
}

bool BlockSand::canFallBelow(World* world, int i, int j, int k)
{
    int l = world->getBlockId(i, j, k);
    if (l == 0)
    {
        return true;
    }
    if (l == Block::fire->blockID)
    {
        return true;
    }
    Material* material = Block::blocksList[l]->blockMaterial;
    if (material == Material::water)
    {
        return true;
    }
    return material == Material::lava;
}

} // namespace RevisionEngine
