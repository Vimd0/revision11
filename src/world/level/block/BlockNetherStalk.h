#pragma once

#include "world/level/block/BlockFlower.h"

namespace RevisionEngine
{

// Nether wart that grows on soul sand.
class BlockNetherStalk : public BlockFlower
{
    friend class Block;
public:
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getRenderType() override;
    void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;

protected:
    BlockNetherStalk(int i);
    bool canThisPlantGrowOnThisBlockID(int i) override;
};

} // namespace RevisionEngine
