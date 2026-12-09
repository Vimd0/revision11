#pragma once

#include "world/level/block/BlockObsidian.h"

namespace RevisionEngine
{

// Glowing obsidian made by the nether reactor.
class BlockGlowingObsidian : public BlockObsidian
{
    friend class Block;
public:
    BlockGlowingObsidian(int i, int j);

    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
};

} // namespace RevisionEngine
