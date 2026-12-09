#include "world/level/block/BlockCake.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/FoodStats.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

BlockCake::BlockCake(int i, int j) : Block(i, j, Material::cake)
{
    setTickOnLoad(true);
}

void BlockCake::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockMetadata(i, j, k);
    float f = 0.0625f;
    float f1 = (float)(1 + l * 2) / 16.0f;
    float f2 = 0.5f;
    setBlockBounds(f1, 0.0f, f, 1.0f - f, f2, 1.0f - f);
}

void BlockCake::setBlockBoundsForItemRender()
{
    float f = 0.0625f;
    float f1 = 0.5f;
    setBlockBounds(f, 0.0f, f, 1.0f - f, f1, 1.0f - f);
}

RevisionEngine::util::AxisAlignedBB* BlockCake::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k);
    float f = 0.0625f;
    float f1 = (float)(1 + l * 2) / 16.0f;
    float f2 = 0.5f;
    return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool((float)i + f1, j, (float)k + f, (float)(i + 1) - f, ((float)j + f2) - f, (float)(k + 1) - f);
}

RevisionEngine::util::AxisAlignedBB* BlockCake::getSelectedBoundingBoxFromPool(World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k);
    float f = 0.0625f;
    float f1 = (float)(1 + l * 2) / 16.0f;
    float f2 = 0.5f;
    return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool((float)i + f1, j, (float)k + f, (float)(i + 1) - f, (float)j + f2, (float)(k + 1) - f);
}

int BlockCake::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (i == 1)
    {
        return blockIndexInTexture;
    }
    if (i == 0)
    {
        return blockIndexInTexture + 3;
    }
    if (j > 0 && i == 4)
    {
        return blockIndexInTexture + 2;
    }
    else
    {
        return blockIndexInTexture + 1;
    }
}

int BlockCake::getBlockTextureFromSide(int i)
{
    if (i == 1)
    {
        return blockIndexInTexture;
    }
    if (i == 0)
    {
        return blockIndexInTexture + 3;
    }
    else
    {
        return blockIndexInTexture + 1;
    }
}

bool BlockCake::renderAsNormalBlock()
{
    return false;
}

bool BlockCake::isOpaqueCube()
{
    return false;
}

bool BlockCake::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    eatCakeSlice(world, i, j, k, entityplayer);
    return true;
}

void BlockCake::onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    eatCakeSlice(world, i, j, k, entityplayer);
}

void BlockCake::eatCakeSlice(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (BetaContent::isBetaWorld(world))
    {
        // Beta cake eats instantly and heals three health points, 
        // with no hunger or full-health gate.
        if (entityplayer->getEntityHealth() < 20)
        {
            entityplayer->heal(3);
            int l = world->getBlockMetadata(i, j, k) + 1;
            if (l >= 6)
            {
                world->setBlockWithNotify(i, j, k, 0);
            }
            else
            {
                world->setBlockMetadataWithNotify(i, j, k, l);
                world->markBlockAsNeedsUpdate(i, j, k);
            }
        }
        return;
    }
    if (entityplayer->canEat(false))
    {
        entityplayer->getFoodStats()->addStats(2, 0.1f);
        int l = world->getBlockMetadata(i, j, k) + 1;
        if (l >= 6)
        {
            world->setBlockWithNotify(i, j, k, 0);
        }
        else
        {
            world->setBlockMetadataWithNotify(i, j, k, l);
            world->markBlockAsNeedsUpdate(i, j, k);
        }
    }
}

bool BlockCake::canPlaceBlockAt(World* world, int i, int j, int k)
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

void BlockCake::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    if (!canBlockStay(world, i, j, k))
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
    }
}

bool BlockCake::canBlockStay(World* world, int i, int j, int k)
{
    (void)i;
    (void)k;
    return world->getBlockMaterial(i, j - 1, k)->isSolid();
}

int BlockCake::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

int BlockCake::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return 0;
}

} // namespace RevisionEngine
