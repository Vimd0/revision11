#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Melon that drops slices.
class BlockMelon : public Block
{
    friend class Block;
protected:
    BlockMelon(int i);

public:
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getBlockTextureFromSide(int i) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random) override;
};

} // namespace RevisionEngine
