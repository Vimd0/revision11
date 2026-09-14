#pragma once

#include "block/Block.h"

namespace RevisionEngine
{

class BlockOre : public Block
{
    friend class Block;
public:
    BlockOre(int i, int j);

    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random) override;
    int damageDropped(int i) override;
};

} // namespace RevisionEngine
