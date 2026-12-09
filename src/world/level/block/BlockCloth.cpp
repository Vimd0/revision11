#include "world/level/block/BlockCloth.h"

#include "world/level/material/Material.h"

namespace RevisionEngine
{

BlockCloth::BlockCloth() : Block(35, 64, Material::cloth)
{
}

int BlockCloth::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    if (j == 0)
    {
        return blockIndexInTexture;
    }
    else
    {
        j = ~(j & 0xf);
        return 113 + ((j & 8) >> 3) + (j & 7) * 16;
    }
}

int BlockCloth::damageDropped(int i)
{
    return i;
}

int BlockCloth::getBlockFromDye(int i)
{
    return ~i & 0xf;
}

int BlockCloth::getDyeFromBlock(int i)
{
    return ~i & 0xf;
}

} // namespace RevisionEngine
