#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Bookshelf that drops books when broken.
class BlockBookshelf : public Block
{
    friend class Block;
public:
    BlockBookshelf(int i, int j);

    int getBlockTextureFromSide(int i) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
};

} // namespace RevisionEngine
