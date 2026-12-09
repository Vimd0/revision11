#include "world/level/block/BlockSapling.h"

#include "world/level/World.h"
#include "world/level/levelgen/feature/WorldGenBigTree.h"
#include "world/level/levelgen/feature/WorldGenForest.h"
#include "world/level/levelgen/feature/WorldGenTaiga2.h"
#include "world/level/levelgen/feature/WorldGenTrees.h"
#include "world/level/levelgen/WorldGenerator.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockSapling::BlockSapling(int i, int j) : BlockFlower(i, j)
{
    float f = 0.4f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, f * 2.0f, 0.5f + f);
}

int BlockSapling::getBlockTextureFromSideAndMetadata(int i, int j)
{
    j &= 3;
    if (j == 1)
    {
        return 63;
    }
    if (j == 2)
    {
        return 79;
    }
    else
    {
        return BlockFlower::getBlockTextureFromSideAndMetadata(i, j);
    }
}

int BlockSapling::damageDropped(int i)
{
    return i & 3;
}

void BlockSapling::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    BlockFlower::updateTick(world, i, j, k, random);
    if (world->getBlockLightValue(i, j + 1, k) >= 9 && random.nextInt(7) == 0)
    {
        int l = world->getBlockMetadata(i, j, k);
        if ((l & 8) == 0)
        {
            world->setBlockMetadataWithNotify(i, j, k, l | 8);
        }
        else
        {
            growTree(world, i, j, k, &random);
        }
    }
}

void BlockSapling::growTree(World* world, int i, int j, int k, RevisionEngine::util::Random* random)
{
    int l = world->getBlockMetadata(i, j, k) & 3;
    world->setBlock(i, j, k, 0);
    WorldGenerator* obj = nullptr;
    if (l == 1)
    {
        obj = new WorldGenTaiga2(true);
    }
    else if (l == 2)
    {
        obj = new WorldGenForest(true);
    }
    else
    {
        obj = new WorldGenTrees(true);
        if (random->nextInt(10) == 0)
        {
            obj = new WorldGenBigTree(true);
        }
    }
    if (!obj->generate(world, *random, i, j, k))
    {
        world->setBlockAndMetadata(i, j, k, blockID, l);
    }
}

} // namespace RevisionEngine
