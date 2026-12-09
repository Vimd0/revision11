#include "world/level/block/BlockWoodSlab.h"

#include "world/level/block/Block.h"
#include "world/item/ItemStack.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockWoodSlab::BlockWoodSlab(int i, bool flag) : BlockStep(i, flag)
{
}

constexpr int kSlabWoodOak = 4;
constexpr int kSlabWoodBirch = 214;
constexpr int kSlabWoodSpruce = kSlabWoodBirch - 16;

int BlockWoodSlab::getBlockTextureFromSideAndMetadata(int, int j)
{
    switch (j & 7)
    {
    case 1:
        return kSlabWoodSpruce;
    case 2:
        return kSlabWoodBirch;
    default:
        return kSlabWoodOak;
    }
}

int BlockWoodSlab::idDropped(int, RevisionEngine::util::Random&, int)
{
    return Block::woodSingleSlab->blockID;
}

int BlockWoodSlab::quantityDropped(RevisionEngine::util::Random&)
{
    return !isDoubleSlab() ? 1 : 2;
}

int BlockWoodSlab::damageDropped(int i)
{
    return i & 7;
}

ItemStack* BlockWoodSlab::createStackedBlock(int i)
{
    return new ItemStack(Block::woodSingleSlab->blockID, 2, i & 7);
}

} // namespace RevisionEngine
