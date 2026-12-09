#include "world/level/block/BlockSponge.h"

#include "world/level/material/Material.h"

namespace RevisionEngine
{

BlockSponge::BlockSponge(int i) : Block(i, Material::sponge)
{
    blockIndexInTexture = 48;
}

} // namespace RevisionEngine
