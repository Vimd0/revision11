#include "world/level/block/BlockLockedChest.h"

#include "world/level/material/Material.h"

namespace RevisionEngine
{

BlockLockedChest::BlockLockedChest(int i) : Block(i, Material::wood)
{
    blockIndexInTexture = 26;
}

int BlockLockedChest::getBlockTextureFromSide(int i)
{
    if (i == 1)
    {
        return blockIndexInTexture - 1;
    }
    if (i == 0)
    {
        return blockIndexInTexture - 1;
    }
    if (i == 3)
    {
        return blockIndexInTexture + 1;
    }
    else
    {
        return blockIndexInTexture;
    }
}

} // namespace RevisionEngine
