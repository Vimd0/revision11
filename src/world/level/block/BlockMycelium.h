#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Mycelium that spreads to dirt and supports mushrooms.
class BlockMycelium : public Block
{
    friend class Block;
public:
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;

protected:
    BlockMycelium(int i);
};

} // namespace RevisionEngine
