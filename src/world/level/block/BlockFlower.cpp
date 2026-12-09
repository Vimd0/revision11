#include "world/level/block/BlockFlower.h"

#include "world/level/material/Material.h"
#include "world/level/World.h"

namespace RevisionEngine
{

BlockFlower::BlockFlower(int i, int j) : Block(i, Material::plants)
{
    blockIndexInTexture = j;
    setTickOnLoad(true);
    float f = 0.2f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, f * 3.0f, 0.5f + f);
}

bool BlockFlower::canPlaceBlockAt(World* world, int i, int j, int k)
{
    return Block::canPlaceBlockAt(world, i, j, k) && canThisPlantGrowOnThisBlockID(world->getBlockId(i, j - 1, k));
}

void BlockFlower::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    Block::onNeighborBlockChange(world, i, j, k, l);
    checkFlowerChange(world, i, j, k);
}

void BlockFlower::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    checkFlowerChange(world, i, j, k);
}

bool BlockFlower::canBlockStay(World* world, int i, int j, int k)
{
    return (world->getFullBlockLightValue(i, j, k) >= 8 || world->canBlockSeeTheSky(i, j, k)) && canThisPlantGrowOnThisBlockID(world->getBlockId(i, j - 1, k));
}

RevisionEngine::util::AxisAlignedBB* BlockFlower::getCollisionBoundingBoxFromPool(World*, int, int, int)
{
    return nullptr;
}

bool BlockFlower::isOpaqueCube()
{
    return false;
}

bool BlockFlower::renderAsNormalBlock()
{
    return false;
}

int BlockFlower::getRenderType()
{
    return 1;
}

bool BlockFlower::canThisPlantGrowOnThisBlockID(int i)
{
    return i == ((Block*)Block::grass)->blockID || i == Block::dirt->blockID || i == Block::tilledField->blockID;
}

void BlockFlower::checkFlowerChange(World* world, int i, int j, int k)
{
    if (!canBlockStay(world, i, j, k))
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
    }
}

} // namespace RevisionEngine
