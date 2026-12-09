#include "world/level/block/BlockGravel.h"

#include "world/item/Item.h"

namespace RevisionEngine
{

BlockGravel::BlockGravel(int i, int j) : BlockSand(i, j)
{
}

int BlockGravel::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    if (random.nextInt(10 - j * 3) == 0)
    {
        return Item::flint->shiftedIndex;
    }
    else
    {
        return blockID;
    }
}

} // namespace RevisionEngine
