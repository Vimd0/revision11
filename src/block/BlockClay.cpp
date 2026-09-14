#include "block/BlockClay.h"

#include "item/Item.h"
#include "block/Material.h"

namespace RevisionEngine
{

BlockClay::BlockClay(int i, int j) : Block(i, j, Material::clay)
{
}

int BlockClay::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::clay->shiftedIndex;
}

int BlockClay::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 4;
}

} // namespace RevisionEngine
