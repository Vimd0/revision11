#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Grass block that spreads to dirt.
class BlockGrass : public Block
{
    friend class Block;
public:
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    int colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int getBlockColor() override;
    int getRenderColor(int i) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;

protected:
    BlockGrass(int i);
};

} // namespace RevisionEngine
