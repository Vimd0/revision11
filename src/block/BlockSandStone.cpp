#include "block/BlockSandStone.h"

#include "block/Material.h"

namespace RevisionEngine
{

BlockSandStone::BlockSandStone(int i) : Block(i, 192, Material::rock)
{
}

int BlockSandStone::getBlockTextureFromSide(int i)
{
    if (i == 1)
    {
        return blockIndexInTexture - 16;
    }
    if (i == 0)
    {
        return blockIndexInTexture + 16;
    }
    else
    {
        return blockIndexInTexture;
    }
}

} // namespace RevisionEngine
