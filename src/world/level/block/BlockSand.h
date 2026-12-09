#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Sand that falls when unsupported.
class BlockSand : public Block
{
    friend class Block;
public:
    static bool fallInstantly;

    BlockSand(int i, int j);

    void onBlockAdded(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    int tickRate() override;

    static bool canFallBelow(World* world, int i, int j, int k);

private:
    void tryToFall(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
