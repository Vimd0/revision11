#include "world/level/block/BlockMushroom.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockMycelium.h"
#include "world/level/World.h"
#include "world/level/levelgen/feature/WorldGenBigMushroom.h"
#include "world/level/levelgen/WorldGenerator.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockMushroom::BlockMushroom(int i, int j) : BlockFlower(i, j)
{
    float f = 0.2f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, f * 2.0f, 0.5f + f);
    setTickOnLoad(true);
}

bool BlockMushroom::canThisPlantGrowOnThisBlockID(int i)
{
    return Block::opaqueCubeLookup[i];
}

void BlockMushroom::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    if (random.nextInt(25) == 0)
    {
        char byte0 = 4;
        int l = 5;
        for (int i1 = i - byte0; i1 <= i + byte0; i1++)
        {
            for (int k1 = k - byte0; k1 <= k + byte0; k1++)
            {
                for (int i2 = j - 1; i2 <= j + 1; i2++)
                {
                    if (world->getBlockId(i1, i2, k1) == blockID && --l <= 0)
                    {
                        return;
                    }
                }
            }
        }
        int j1 = (i + random.nextInt(3)) - 1;
        int l1 = (j + random.nextInt(2)) - random.nextInt(2);
        int j2 = (k + random.nextInt(3)) - 1;
        for (int k2 = 0; k2 < 4; k2++)
        {
            if (world->isAirBlock(j1, l1, j2) && canBlockStay(world, j1, l1, j2))
            {
                i = j1;
                j = l1;
                k = j2;
            }
            j1 = (i + random.nextInt(3)) - 1;
            l1 = (j + random.nextInt(2)) - random.nextInt(2);
            j2 = (k + random.nextInt(3)) - 1;
        }
        if (world->isAirBlock(j1, l1, j2) && canBlockStay(world, j1, l1, j2))
        {
            world->setBlockWithNotify(j1, l1, j2, blockID);
        }
    }
}

bool BlockMushroom::canBlockStay(World* world, int i, int j, int k)
{
    if (j < 0 || j >= world->worldHeight)
    {
        return false;
    }
    else
    {
        int l = world->getBlockId(i, j - 1, k);
        return l == Block::mycelium->blockID || world->getFullBlockLightValue(i, j, k) < 13 && canThisPlantGrowOnThisBlockID(l);
    }
}

bool BlockMushroom::fertilizeMushroom(World* world, int i, int j, int k, RevisionEngine::util::Random* random)
{
    int l = world->getBlockMetadata(i, j, k);
    world->setBlock(i, j, k, 0);
    WorldGenBigMushroom* worldgenbigmushroom = nullptr;
    if (blockID == Block::mushroomBrown->blockID)
    {
        worldgenbigmushroom = new WorldGenBigMushroom(0);
    }
    else if (blockID == Block::mushroomRed->blockID)
    {
        worldgenbigmushroom = new WorldGenBigMushroom(1);
    }
    if (worldgenbigmushroom == nullptr || !worldgenbigmushroom->generate(world, *random, i, j, k))
    {
        world->setBlockAndMetadata(i, j, k, blockID, l);
        return false;
    }
    else
    {
        return true;
    }
}

} // namespace RevisionEngine
