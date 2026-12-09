#include "world/level/block/BlockStoneBrick.h"

#include "world/level/material/Material.h"

namespace RevisionEngine
{

BlockStoneBrick::BlockStoneBrick(int i) : Block(i, 54, Material::rock)
{
}

int BlockStoneBrick::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    switch (j)
    {
        default:
            return 54;
        case 1:
            return 100;
        case 2:
            return 101;
    }
}

int BlockStoneBrick::damageDropped(int i)
{
    return i;
}

} // namespace RevisionEngine
