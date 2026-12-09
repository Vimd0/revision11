#pragma once

#include "world/level/block/BlockFlower.h"

namespace RevisionEngine
{

// Pumpkin or melon stem that grows fruit.
class BlockStem : public BlockFlower
{
    friend class Block;
public:
    BlockStem(int i, Block* block);

    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void fertilizeStem(World* world, int i, int j, int k);
    int getRenderColor(int i) override;
    int colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    void setBlockBoundsForItemRender() override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int getRenderType() override;
    void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int func_35296_f(IBlockAccess* iblockaccess, int i, int j, int k);

protected:
    bool canThisPlantGrowOnThisBlockID(int i) override;

private:
    float func_35295_j(World* world, int i, int j, int k);
    Block* fruitType;
};

} // namespace RevisionEngine
