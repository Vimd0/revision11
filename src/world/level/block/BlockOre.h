#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Ore that drops its item and follows silk touch rules.
class BlockOre : public Block
{
    friend class Block;
public:
    BlockOre(int i, int j);

    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random) override;
    int damageDropped(int i) override;
    void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1) override;
};

} // namespace RevisionEngine
