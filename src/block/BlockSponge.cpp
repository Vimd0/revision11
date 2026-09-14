#include "block/BlockSponge.h"

#include "block/Material.h"

namespace RevisionEngine
{

BlockSponge::BlockSponge(int i) : Block(i, Material::sponge)
{
    blockIndexInTexture = 48;
}

} // namespace RevisionEngine
