#include "block/BlockSnowBlock.h"

#include "item/Item.h"
#include "block/Material.h"

namespace RevisionEngine
{

BlockSnowBlock::BlockSnowBlock(int i, int j) : Block(i, j, Material::craftedSnow)
{
    setTickOnLoad(true);
}

int BlockSnowBlock::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::snowball->shiftedIndex;
}

int BlockSnowBlock::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 4;
}

} // namespace RevisionEngine
