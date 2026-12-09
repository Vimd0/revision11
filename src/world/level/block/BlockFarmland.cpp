#include "world/level/block/BlockFarmland.h"

#include "world/level/material/Material.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockFarmland::BlockFarmland(int i) : Block(i, Material::ground)
{
    blockIndexInTexture = 87;
    setTickOnLoad(true);
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.9375f, 1.0f);
    setLightOpacity(255);
}

RevisionEngine::util::AxisAlignedBB* BlockFarmland::getCollisionBoundingBoxFromPool(World*, int i, int j, int k)
{
    return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(i + 0, j + 0, k + 0, i + 1, j + 1, k + 1);
}

bool BlockFarmland::isOpaqueCube()
{
    return false;
}

bool BlockFarmland::renderAsNormalBlock()
{
    return false;
}

int BlockFarmland::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (i == 1 && j > 0)
    {
        return blockIndexInTexture - 1;
    }
    if (i == 1)
    {
        return blockIndexInTexture;
    }
    else
    {
        return 2;
    }
}

void BlockFarmland::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    if (isWaterNearby(world, i, j, k) || world->canLightningStrikeAt(i, j + 1, k))
    {
        world->setBlockMetadataWithNotify(i, j, k, 7);
    }
    else
    {
        int l = world->getBlockMetadata(i, j, k);
        if (l > 0)
        {
            world->setBlockMetadataWithNotify(i, j, k, l - 1);
        }
        else if (!isCropsNearby(world, i, j, k))
        {
            world->setBlockWithNotify(i, j, k, Block::dirt->blockID);
        }
    }
}

void BlockFarmland::func_43001_a(World* world, int i, int j, int k, Entity*, float f)
{
    if (BetaContent::isBetaWorld(world))
    {
        return;
    }
    if (world->rand->nextFloat() < f - 0.5f)
    {
        world->setBlockWithNotify(i, j, k, Block::dirt->blockID);
    }
}

void BlockFarmland::onEntityWalking(World* world, int i, int j, int k, Entity* entity)
{
    if (!BetaContent::isBetaWorld(world) || entity == nullptr)
    {
        return;
    }
    if (world->rand->nextInt(4) == 0)
    {
        world->setBlockWithNotify(i, j, k, Block::dirt->blockID);
    }
}

bool BlockFarmland::isCropsNearby(World* world, int i, int j, int k)
{
    int l = 0;
    for (int i1 = i - l; i1 <= i + l; i1++)
    {
        for (int j1 = k - l; j1 <= k + l; j1++)
        {
            int k1 = world->getBlockId(i1, j + 1, j1);
            if (k1 == Block::crops->blockID || k1 == Block::melonStem->blockID || k1 == Block::pumpkinStem->blockID)
            {
                return true;
            }
        }
    }
    return false;
}

bool BlockFarmland::isWaterNearby(World* world, int i, int j, int k)
{
    for (int l = i - 4; l <= i + 4; l++)
    {
        for (int i1 = j; i1 <= j + 1; i1++)
        {
            for (int j1 = k - 4; j1 <= k + 4; j1++)
            {
                if (world->getBlockMaterial(l, i1, j1) == Material::water)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

void BlockFarmland::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    Block::onNeighborBlockChange(world, i, j, k, l);
    Material* material = world->getBlockMaterial(i, j + 1, k);
    if (material->isSolid())
    {
        world->setBlockWithNotify(i, j, k, Block::dirt->blockID);
    }
}

int BlockFarmland::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    return Block::dirt->idDropped(0, random, j);
}

} // namespace RevisionEngine
