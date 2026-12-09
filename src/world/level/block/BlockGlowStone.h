#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Glowstone that lights its surroundings.
class BlockGlowStone : public Block
{
    friend class Block;
public:
    BlockGlowStone(int i, int j, Material* material);

    int quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
};

} // namespace RevisionEngine
