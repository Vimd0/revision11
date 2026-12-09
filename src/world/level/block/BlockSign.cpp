#include "world/level/block/BlockSign.h"

#include "world/item/Item.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntitySign.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

BlockSign::BlockSign(int i, const void* class1, bool flag) : BlockContainer(i, Material::wood), signEntityClass(class1), isFreestanding(flag)
{
    blockIndexInTexture = 4;
    float f = 0.25f;
    float f1 = 1.0f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, f1, 0.5f + f);
}

RevisionEngine::util::AxisAlignedBB* BlockSign::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

RevisionEngine::util::AxisAlignedBB* BlockSign::getSelectedBoundingBoxFromPool(World* world, int i, int j, int k)
{
    setBlockBoundsBasedOnState(world, i, j, k);
    return BlockContainer::getSelectedBoundingBoxFromPool(world, i, j, k);
}

void BlockSign::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    if (isFreestanding)
    {
        return;
    }
    int l = iblockaccess->getBlockMetadata(i, j, k);
    float f = 0.28125f;
    float f1 = 0.78125f;
    float f2 = 0.0f;
    float f3 = 1.0f;
    float f4 = 0.125f;
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    if (l == 2)
    {
        setBlockBounds(f2, f, 1.0f - f4, f3, f1, 1.0f);
    }
    if (l == 3)
    {
        setBlockBounds(f2, f, 0.0f, f3, f1, f4);
    }
    if (l == 4)
    {
        setBlockBounds(1.0f - f4, f, f2, 1.0f, f1, f3);
    }
    if (l == 5)
    {
        setBlockBounds(0.0f, f, f2, f4, f1, f3);
    }
}

int BlockSign::getRenderType()
{
    return -1;
}

bool BlockSign::renderAsNormalBlock()
{
    return false;
}

bool BlockSign::isOpaqueCube()
{
    return false;
}

int BlockSign::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::sign->shiftedIndex;
}

TileEntity* BlockSign::getBlockEntity()
{
    return new TileEntitySign();
}

void BlockSign::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    bool flag = false;
    if (isFreestanding)
    {
        if (!world->getBlockMaterial(i, j - 1, k)->isSolid())
        {
            flag = true;
        }
    }
    else
    {
        int i1 = world->getBlockMetadata(i, j, k);
        flag = true;
        if (i1 == 2 && world->getBlockMaterial(i, j, k + 1)->isSolid())
        {
            flag = false;
        }
        if (i1 == 3 && world->getBlockMaterial(i, j, k - 1)->isSolid())
        {
            flag = false;
        }
        if (i1 == 4 && world->getBlockMaterial(i + 1, j, k)->isSolid())
        {
            flag = false;
        }
        if (i1 == 5 && world->getBlockMaterial(i - 1, j, k)->isSolid())
        {
            flag = false;
        }
    }
    if (flag)
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
    }
    BlockContainer::onNeighborBlockChange(world, i, j, k, l);
}

} // namespace RevisionEngine
