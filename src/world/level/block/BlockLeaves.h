#pragma once

#include "world/level/block/BlockLeavesBase.h"

namespace RevisionEngine
{

// Leaves that decay without logs nearby.
class BlockLeaves : public BlockLeavesBase
{
    friend class Block;
public:
    int getBlockColor() override;
    int getRenderColor(int i) override;
    int colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1) override;
    void harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l) override;
    bool isOpaqueCube() override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    void setGraphicsLevel(bool flag);

protected:
    BlockLeaves(int i, int j);
    int damageDropped(int i) override;

private:
    void removeLeaves(World* world, int i, int j, int k);

    int baseIndexInPNG;
    int* adjacentTreeBlocks;
};

} // namespace RevisionEngine
