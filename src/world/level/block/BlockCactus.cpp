#include "world/level/block/BlockCactus.h"

#include "world/level/block/Block.h"
#include "world/entity/DamageSource.h"
#include "world/entity/Entity.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockCactus::BlockCactus(int i, int j) : Block(i, j, Material::cactus)
{
    setTickOnLoad(true);
}

void BlockCactus::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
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

RevisionEngine::util::AxisAlignedBB* BlockCactus::getCollisionBoundingBoxFromPool(World*, int i, int j, int k)
{
    float f = 0.0625f;
    return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(static_cast<double>(static_cast<float>(i) + f), static_cast<double>(j), static_cast<double>(static_cast<float>(k) + f), static_cast<double>(static_cast<float>(i + 1) - f), static_cast<double>(static_cast<float>(j + 1) - f), static_cast<double>(static_cast<float>(k + 1) - f));
}

RevisionEngine::util::AxisAlignedBB* BlockCactus::getSelectedBoundingBoxFromPool(World*, int i, int j, int k)
{
    float f = 0.0625f;
    return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(static_cast<double>(static_cast<float>(i) + f), static_cast<double>(j), static_cast<double>(static_cast<float>(k) + f), static_cast<double>(static_cast<float>(i + 1) - f), static_cast<double>(j + 1), static_cast<double>(static_cast<float>(k + 1) - f));
}

int BlockCactus::getBlockTextureFromSide(int i)
{
    if (i == 1)
    {
        return blockIndexInTexture - 1;
    }
    if (i == 0)
    {
        return blockIndexInTexture + 1;
    }
    else
    {
        return blockIndexInTexture;
    }
}

bool BlockCactus::renderAsNormalBlock()
{
    return false;
}

bool BlockCactus::isOpaqueCube()
{
    return false;
}

int BlockCactus::getRenderType()
{
    return 13;
}

bool BlockCactus::canPlaceBlockAt(World* world, int i, int j, int k)
{
    if (!Block::canPlaceBlockAt(world, i, j, k))
    {
        return false;
    }
    else
    {
        return canBlockStay(world, i, j, k);
    }
}

void BlockCactus::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    if (!canBlockStay(world, i, j, k))
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
    }
}

bool BlockCactus::canBlockStay(World* world, int i, int j, int k)
{
    if (world->getBlockMaterial(i - 1, j, k)->isSolid())
    {
        return false;
    }
    if (world->getBlockMaterial(i + 1, j, k)->isSolid())
    {
        return false;
    }
    if (world->getBlockMaterial(i, j, k - 1)->isSolid())
    {
        return false;
    }
    if (world->getBlockMaterial(i, j, k + 1)->isSolid())
    {
        return false;
    }
    else
    {
        int l = world->getBlockId(i, j - 1, k);
        return l == Block::cactus->blockID || l == Block::sand->blockID;
    }
}

void BlockCactus::onEntityCollidedWithBlock(World*, int , int, int, Entity* entity)
{
    entity->attackEntityFrom(DamageSource::cactus, 1);
}

} // namespace RevisionEngine
