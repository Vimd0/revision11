#pragma once

#include "world/level/block/BlockFlower.h"

namespace RevisionEngine
{

// Sapling that grows into a tree.
class BlockSapling : public BlockFlower
{
    friend class Block;
public:
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void growTree(World* world, int i, int j, int k, RevisionEngine::util::Random* random);

protected:
    BlockSapling(int i, int j);
    int damageDropped(int i) override;
};

} // namespace RevisionEngine
