#include "world/level/block/BlockSnow.h"

#include "util/Random.h"
#include "world/level/block/BlockLeaves.h"
#include "world/level/IBlockAccess.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "world/entity/player/EntityPlayer.h"
#include "stats/StatList.h"

namespace RevisionEngine
{

BlockSnow::BlockSnow(int i, int j) : Block(i, j, Material::snow)
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.125f, 1.0f);
    setTickOnLoad(true);
}

bool BlockSnow::isOpaqueCube()
{
    return false;
}

bool BlockSnow::renderAsNormalBlock()
{
    return false;
}

void BlockSnow::harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l)
{
    int i1 = Item::snowball->shiftedIndex;
    int j1 = l & 7;
    dropBlockAsItem_do(world, i, j, k, new ItemStack(i1, j1 + 1, 0));
    world->setBlockWithNotify(i, j, k, 0);
    entityplayer->addStat(StatList::mineBlockStatArray[static_cast<std::size_t>(blockID)], 1);
}

int BlockSnow::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::snowball->shiftedIndex;
}

int BlockSnow::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

RevisionEngine::util::AxisAlignedBB* BlockSnow::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k) & 7;
    if (l >= 3)
    {
        return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(static_cast<double>(i) + minX, static_cast<double>(j) + minY, static_cast<double>(k) + minZ, static_cast<double>(i) + maxX, static_cast<float>(j) + 0.5f, static_cast<double>(k) + maxZ);
    }
    else
    {
        return nullptr;
    }
}

void BlockSnow::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockMetadata(i, j, k) & 7;
    float f = static_cast<float>(2 * (1 + l)) / 16.0f;
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, f, 1.0f);
}

bool BlockSnow::canPlaceBlockAt(World* world, int i, int j, int k)
{
    int l = world->getBlockId(i, j - 1, k);
    if (l == 0 || l != Block::leaves->blockID && !Block::blocksList[l]->isOpaqueCube())
    {
        return false;
    }
    else
    {
        return world->getBlockMaterial(i, j - 1, k)->getIsSolid();
    }
}

void BlockSnow::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    func_314_h(world, i, j, k);
}

bool BlockSnow::func_314_h(World* world, int i, int j, int k)
{
    if (!canPlaceBlockAt(world, i, j, k))
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
        return false;
    }
    else
    {
        return true;
    }
}

void BlockSnow::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    if (world->getSavedLightValue(EnumSkyBlock::Block, i, j, k) > 11)
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
    }
}

bool BlockSnow::shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    if (l == 1)
    {
        return true;
    }
    else
    {
        return Block::shouldSideBeRendered(iblockaccess, i, j, k, l);
    }
}

} // namespace RevisionEngine
