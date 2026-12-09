#pragma once

#include "world/level/block/BlockFlower.h"

namespace RevisionEngine
{

// Wheat crops that grow in stages.
class BlockCrops : public BlockFlower
{
    friend class Block;
public:
    BlockCrops(int i, int j);

    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void fertilize(World* world, int i, int j, int k);
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getRenderType() override;
    void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;

protected:
    bool canThisPlantGrowOnThisBlockID(int i) override;

private:
    float getGrowthRate(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
