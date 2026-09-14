#pragma once

#include "block/BlockSand.h"

namespace RevisionEngine
{

class BlockGravel : public BlockSand
{
    friend class Block;
public:
    BlockGravel(int i, int j);

    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
};

} // namespace RevisionEngine
