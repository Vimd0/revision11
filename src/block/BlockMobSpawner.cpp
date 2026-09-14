#include "block/BlockMobSpawner.h"

#include "block/Material.h"
#include "tileentity/TileEntityMobSpawner.h"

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

} // namespace RevisionEngine
