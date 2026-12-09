#pragma once

#include "world/level/block/BlockLeavesBase.h"

namespace RevisionEngine
{

// Carried leaves block with a fixed texture.
class BlockCarriedLeaves : public BlockLeavesBase
{
    friend class Block;
public:
    BlockCarriedLeaves(int i, int j);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getRenderBlockPass() override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
};

} // namespace RevisionEngine
