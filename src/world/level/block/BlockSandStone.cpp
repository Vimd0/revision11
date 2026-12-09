#include "world/level/block/BlockSandStone.h"

#include "world/level/material/Material.h"

namespace RevisionEngine
{

BlockSandStone::BlockSandStone(int i) : Block(i, 192, Material::rock)
{
}

int BlockSandStone::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (i != 1 && (i != 0 || (j != 1 && j != 2)))
    {
        if (i == 0)
        {
            return blockIndexInTexture + 16;
        }

        const int sides[3] = {blockIndexInTexture, 229, 230};
        if (j < 0 || j >= 3)
        {
            j = 0;
        }

        return sides[j];
    }

    return blockIndexInTexture - 16;
}

int BlockSandStone::getBlockTextureFromSide(int i)
{
    return getBlockTextureFromSideAndMetadata(i, 0);
}

int BlockSandStone::damageDropped(int i)
{
    return i;
}

} // namespace RevisionEngine
