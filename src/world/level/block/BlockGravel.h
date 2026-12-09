#pragma once

#include "world/level/block/BlockSand.h"

namespace RevisionEngine
{

// Gravel that can drop flint.
class BlockGravel : public BlockSand
{
    friend class Block;
public:
    BlockGravel(int i, int j);

    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
};

} // namespace RevisionEngine
