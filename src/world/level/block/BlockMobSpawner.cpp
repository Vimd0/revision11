#include "world/level/block/BlockMobSpawner.h"

#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntityMobSpawner.h"
#include "util/Random.h"
#include "world/level/World.h"

namespace RevisionEngine
{

BlockMobSpawner::BlockMobSpawner(int i, int j) : BlockContainer(i, j, Material::rock)
{
}

TileEntity* BlockMobSpawner::getBlockEntity()
{
    return new TileEntityMobSpawner();
}

int BlockMobSpawner::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return 0;
}

int BlockMobSpawner::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

bool BlockMobSpawner::isOpaqueCube()
{
    return false;
}

void BlockMobSpawner::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    Block::dropBlockAsItemWithChance(world, i, j, k, l, f, i1);
    const int j1 = 15 + world->rand->nextInt(15) + world->rand->nextInt(15);
    dropXpOnBlockBreak(world, i, j, k, j1);
}

} // namespace RevisionEngine
