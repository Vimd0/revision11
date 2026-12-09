#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class BlockStone : public Block
{
    friend class Block;
public:
    BlockStone(int i, int j);

    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
};

} // namespace RevisionEngine
