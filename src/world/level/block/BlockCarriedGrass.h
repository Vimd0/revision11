#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Carried grass block with a fixed texture.
class BlockCarriedGrass : public Block
{
    friend class Block;
public:
    BlockCarriedGrass(int i, int j);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
};

} // namespace RevisionEngine
