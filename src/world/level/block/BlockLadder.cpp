#include "world/level/block/BlockLadder.h"

#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "world/level/levelgen/BetaContent.h"

namespace RevisionEngine
{

BlockLadder::BlockLadder(int i, int j) : Block(i, j, Material::circuits)
{
}

RevisionEngine::util::AxisAlignedBB* BlockLadder::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    if (!BetaContent::isBetaWorld(world))
    {
        return nullptr;
    }
    int l = world->getBlockMetadata(i, j, k);
    float f = 0.125f;
    if (l == 2)
    {
        setBlockBounds(0.0f, 0.0f, 1.0f - f, 1.0f, 1.0f, 1.0f);
    }
    if (l == 3)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, f);
    }
    if (l == 4)
    {
        setBlockBounds(1.0f - f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    }
    if (l == 5)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, f, 1.0f, 1.0f);
    }
    return Block::getCollisionBoundingBoxFromPool(world, i, j, k);
}

RevisionEngine::util::AxisAlignedBB* BlockLadder::getSelectedBoundingBoxFromPool(World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k);
    float f = 0.125f;
    if (l == 2)
    {
        setBlockBounds(0.0f, 0.0f, 1.0f - f, 1.0f, 1.0f, 1.0f);
    }
    if (l == 3)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, f);
    }
    if (l == 4)
    {
        setBlockBounds(1.0f - f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    }
    if (l == 5)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, f, 1.0f, 1.0f);
    }
    return Block::getSelectedBoundingBoxFromPool(world, i, j, k);
}

bool BlockLadder::isOpaqueCube()
{
    return false;
}

bool BlockLadder::renderAsNormalBlock()
{
    return false;
}

int BlockLadder::getRenderType()
{
    return 8;
}

bool BlockLadder::canPlaceBlockAt(World* world, int i, int j, int k)
{
    (void)j;
    if (world->isBlockNormalCube(i - 1, j, k))
    {
        return true;
    }
    if (world->isBlockNormalCube(i + 1, j, k))
    {
        return true;
    }
    if (world->isBlockNormalCube(i, j, k - 1))
    {
        return true;
    }
    return world->isBlockNormalCube(i, j, k + 1);
}

void BlockLadder::onBlockPlaced(World* world, int i, int j, int k, int l)
{
    int i1 = world->getBlockMetadata(i, j, k);
    if ((i1 == 0 || l == 2) && world->isBlockNormalCube(i, j, k + 1))
    {
        i1 = 2;
    }
    if ((i1 == 0 || l == 3) && world->isBlockNormalCube(i, j, k - 1))
    {
        i1 = 3;
    }
    if ((i1 == 0 || l == 4) && world->isBlockNormalCube(i + 1, j, k))
    {
        i1 = 4;
    }
    if ((i1 == 0 || l == 5) && world->isBlockNormalCube(i - 1, j, k))
    {
        i1 = 5;
    }
    world->setBlockMetadataWithNotify(i, j, k, i1);
}

void BlockLadder::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    int i1 = world->getBlockMetadata(i, j, k);
    bool flag = false;
    if (i1 == 2 && world->isBlockNormalCube(i, j, k + 1))
    {
        flag = true;
    }
    if (i1 == 3 && world->isBlockNormalCube(i, j, k - 1))
    {
        flag = true;
    }
    if (i1 == 4 && world->isBlockNormalCube(i + 1, j, k))
    {
        flag = true;
    }
    if (i1 == 5 && world->isBlockNormalCube(i - 1, j, k))
    {
        flag = true;
    }
    if (!flag)
    {
        dropBlockAsItem(world, i, j, k, i1, 0);
        world->setBlockWithNotify(i, j, k, 0);
    }
    Block::onNeighborBlockChange(world, i, j, k, l);
}

int BlockLadder::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 1;
}

} // namespace RevisionEngine
