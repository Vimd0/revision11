#include "world/level/block/BlockBreakable.h"

#include "world/level/IBlockAccess.h"

namespace RevisionEngine
{

BlockBreakable::BlockBreakable(int i, int j, Material* material, bool flag) : Block(i, j, material) , localFlag(flag)
{
}

bool BlockBreakable::isOpaqueCube()
{
    return false;
}

bool BlockBreakable::shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    int i1 = iblockaccess->getBlockId(i, j, k);
    if (!localFlag && i1 == blockID)
    {
        return false;
    }
    return Block::shouldSideBeRendered(iblockaccess, i, j, k, l);
}

} // namespace RevisionEngine
