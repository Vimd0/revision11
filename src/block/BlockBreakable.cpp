#include "block/BlockBreakable.h"

namespace RevisionEngine
{

BlockBreakable::BlockBreakable(int i, int j, Material* material, bool flag) : Block(i, j, material) , localFlag(flag)
{
}

bool BlockBreakable::isOpaqueCube()
{
    return false;
}

} // namespace RevisionEngine
