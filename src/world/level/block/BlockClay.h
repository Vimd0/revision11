#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Clay block that drops clay balls.
class BlockClay : public Block
{
    friend class Block;
public:
    BlockClay(int i, int j);

    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
};

} // namespace RevisionEngine
