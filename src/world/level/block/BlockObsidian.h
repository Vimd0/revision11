#pragma once

#include "world/level/block/BlockStone.h"

namespace RevisionEngine
{

// Obsidian that resists explosions.
class BlockObsidian : public BlockStone
{
    friend class Block;
public:
    BlockObsidian(int i, int j);

    int quantityDropped(RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
};

} // namespace RevisionEngine
