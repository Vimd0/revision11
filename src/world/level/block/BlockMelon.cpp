#include "world/level/block/BlockMelon.h"

#include "world/item/Item.h"
#include "world/level/material/Material.h"

namespace RevisionEngine
{

BlockMelon::BlockMelon(int i) : Block(i, Material::pumpkin)
{
    blockIndexInTexture = 136;
}

int BlockMelon::getBlockTextureFromSideAndMetadata(int i, int)
{
    return i != 1 && i != 0 ? 136 : 137;
}

int BlockMelon::getBlockTextureFromSide(int i)
{
    return i != 1 && i != 0 ? 136 : 137;
}

int BlockMelon::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::melon->shiftedIndex;
}

int BlockMelon::quantityDropped(RevisionEngine::util::Random& random)
{
    return 3 + random.nextInt(5);
}

int BlockMelon::quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random)
{
    int j = quantityDropped(random) + random.nextInt(1 + i);
    if (j > 9)
    {
        j = 9;
    }
    return j;
}

} // namespace RevisionEngine
