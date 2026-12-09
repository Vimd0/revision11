#include "world/level/block/BlockCarriedLeaves.h"

namespace RevisionEngine
{

BlockCarriedLeaves::BlockCarriedLeaves(int i, int j) : BlockLeavesBase(i, j, Material::leaves, false)
{
}

int BlockCarriedLeaves::getBlockTextureFromSideAndMetadata(int, int)
{
    return blockIndexInTexture;
}

int BlockCarriedLeaves::getRenderBlockPass()
{
    return 1;
}

int BlockCarriedLeaves::quantityDropped(RevisionEngine::util::Random&)
{
    return 0;
}

int BlockCarriedLeaves::idDropped(int, RevisionEngine::util::Random&, int)
{
    return 0;
}

} // namespace RevisionEngine
