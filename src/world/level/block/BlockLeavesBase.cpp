#include "world/level/block/BlockLeavesBase.h"

namespace RevisionEngine
{

BlockLeavesBase::BlockLeavesBase(int i, int j, Material* material, bool flag) : Block(i, j, material), graphicsLevel(flag)
{
}

bool BlockLeavesBase::isOpaqueCube()
{
    return false;
}

} // namespace RevisionEngine
