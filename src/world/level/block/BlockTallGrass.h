#pragma once

#include "world/level/block/BlockFlower.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

// Tall grass and fern block.
class BlockTallGrass : public BlockFlower
{
    friend class Block;
public:
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getBlockColor() override;
    int getRenderColor(int i) override;
    int colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random) override;
    void harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l) override;

protected:
    BlockTallGrass(int i, int j);
};

} // namespace RevisionEngine
