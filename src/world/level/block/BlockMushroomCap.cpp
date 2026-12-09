#include "world/level/block/BlockMushroomCap.h"

#include "world/level/block/BlockFlower.h"
#include "world/level/material/Material.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockMushroomCap::BlockMushroomCap(int i, Material* material, int j, int k) : Block(i, j, material), mushroomType(k)
{
}

int BlockMushroomCap::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (j == 10 && i > 1)
    {
        return blockIndexInTexture - 1;
    }
    if (j >= 1 && j <= 9 && i == 1)
    {
        return blockIndexInTexture - 16 - mushroomType;
    }
    if (j >= 1 && j <= 3 && i == 2)
    {
        return blockIndexInTexture - 16 - mushroomType;
    }
    if (j >= 7 && j <= 9 && i == 3)
    {
        return blockIndexInTexture - 16 - mushroomType;
    }
    if ((j == 1 || j == 4 || j == 7) && i == 4)
    {
        return blockIndexInTexture - 16 - mushroomType;
    }
    if ((j == 3 || j == 6 || j == 9) && i == 5)
    {
        return blockIndexInTexture - 16 - mushroomType;
    }
    if (j == 14)
    {
        return blockIndexInTexture - 16 - mushroomType;
    }
    if (j == 15)
    {
        return blockIndexInTexture - 1;
    }
    else
    {
        return blockIndexInTexture;
    }
}

int BlockMushroomCap::quantityDropped(RevisionEngine::util::Random& random)
{
    int i = random.nextInt(10) - 7;
    if (i < 0)
    {
        i = 0;
    }
    return i;
}

int BlockMushroomCap::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Block::mushroomBrown->blockID + mushroomType;
}

} // namespace RevisionEngine
