#include "world/level/block/BlockReed.h"

#include "world/level/block/Block.h"
#include "world/item/Item.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockReed::BlockReed(int i, int j) : Block(i, Material::plants)
{
    blockIndexInTexture = j;
    float f = 0.375f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, 1.0f, 0.5f + f);
    setTickOnLoad(true);
}

void BlockReed::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    if (world->isAirBlock(i, j + 1, k))
    {
        int l;
        for (l = 1; world->getBlockId(i, j - l, k) == blockID; l++)
    {
        }
        if (l < 3)
        {
            int i1 = world->getBlockMetadata(i, j, k);
            if (i1 == 15)
            {
                world->setBlockWithNotify(i, j + 1, k, blockID);
                world->setBlockMetadataWithNotify(i, j, k, 0);
            }
            else
            {
                world->setBlockMetadataWithNotify(i, j, k, i1 + 1);
            }
        }
    }
}

bool BlockReed::canPlaceBlockAt(World* world, int i, int j, int k)
{
    (void)k;
    int l = world->getBlockId(i, j - 1, k);
    if (l == blockID)
    {
        return true;
    }
    if (l != ((Block*)Block::grass)->blockID && l != Block::dirt->blockID && l != Block::sand->blockID)
    {
        return false;
    }
    if (world->getBlockMaterial(i - 1, j - 1, k) == Material::water)
    {
        return true;
    }
    if (world->getBlockMaterial(i + 1, j - 1, k) == Material::water)
    {
        return true;
    }
    if (world->getBlockMaterial(i, j - 1, k - 1) == Material::water)
    {
        return true;
    }
    return world->getBlockMaterial(i, j - 1, k + 1) == Material::water;
}

void BlockReed::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    checkBlockCoordValid(world, i, j, k);
}

bool BlockReed::canBlockStay(World* world, int i, int j, int k)
{
    return canPlaceBlockAt(world, i, j, k);
}

RevisionEngine::util::AxisAlignedBB* BlockReed::getCollisionBoundingBoxFromPool(World* /*world*/, int /*i*/, int /*j*/, int /*k*/)
{
    return nullptr;
}

int BlockReed::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::reed->shiftedIndex;
}

bool BlockReed::isOpaqueCube()
{
    return false;
}

bool BlockReed::renderAsNormalBlock()
{
    return false;
}

int BlockReed::getRenderType()
{
    return 1;
}

void BlockReed::checkBlockCoordValid(World* world, int i, int j, int k)
{
    if (!canBlockStay(world, i, j, k))
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
    }
}

} // namespace RevisionEngine
