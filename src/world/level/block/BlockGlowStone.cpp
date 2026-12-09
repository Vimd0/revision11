#include "world/level/block/BlockGlowStone.h"

#include "world/item/Item.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

BlockGlowStone::BlockGlowStone(int i, int j, Material* material) : Block(i, j, material)
{
}

int BlockGlowStone::quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random)
{
    return RevisionEngine::util::MathHelper::clamp_int(quantityDropped(random) + random.nextInt(i + 1), 1, 4);
}

int BlockGlowStone::quantityDropped(RevisionEngine::util::Random& random)
{
    return 2 + random.nextInt(3);
}

int BlockGlowStone::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::lightStoneDust->shiftedIndex;
}

} // namespace RevisionEngine
