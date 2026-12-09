#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class BlockSnowBlock : public Block
{
    friend class Block;
protected:
    BlockSnowBlock(int i, int j);

public:
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
};

} // namespace RevisionEngine
