#include "world/level/block/BlockGlass.h"

namespace RevisionEngine
{

BlockGlass::BlockGlass(int i, int j, Material* material, bool flag) : BlockBreakable(i, j, material, flag)
{
}

int BlockGlass::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

int BlockGlass::getRenderBlockPass()
{
    return 0;
}

} // namespace RevisionEngine
