#pragma once

#include "world/level/block/BlockFlower.h"

namespace RevisionEngine
{

// Mushroom that can grow into a giant mushroom.
class BlockMushroom : public BlockFlower
{
    friend class Block;
public:
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    bool canBlockStay(World* world, int i, int j, int k) override;
    bool fertilizeMushroom(World* world, int i, int j, int k, RevisionEngine::util::Random* random);

protected:
    BlockMushroom(int i, int j);

    bool canThisPlantGrowOnThisBlockID(int i) override;
};

} // namespace RevisionEngine
