#include "world/level/block/BlockLilyPad.h"

#include "world/level/block/Block.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

BlockLilyPad::BlockLilyPad(int i, int j) : BlockFlower(i, j)
{
    float f = 0.5f;
    float f1 = 0.015625f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, f1, 0.5f + f);
}

int BlockLilyPad::getRenderType()
{
    return 23;
}

RevisionEngine::util::AxisAlignedBB* BlockLilyPad::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    (void)world;
    return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool((double)i + minX, (double)j + minY, (double)k + minZ, (double)i + maxX, (double)j + maxY, (double)k + maxZ);
}

int BlockLilyPad::getBlockColor()
{
    return 0x208030;
}

int BlockLilyPad::getRenderColor(int i)
{
    (void)i;
    return 0x208030;
}

int BlockLilyPad::colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k)
{
    (void)iblockaccess;
    (void)i;
    (void)j;
    (void)k;
    return 0x208030;
}

bool BlockLilyPad::canThisPlantGrowOnThisBlockID(int i)
{
    return i == Block::waterStill->blockID;
}

bool BlockLilyPad::canBlockStay(World* world, int i, int j, int k)
{
    (void)i;
    (void)k;
    if (j < 0 || j >= world->worldHeight)
    {
        return false;
    }
    else
    {
        return world->getBlockMaterial(i, j - 1, k) == Material::water && world->getBlockMetadata(i, j - 1, k) == 0;
    }
}

} // namespace RevisionEngine
