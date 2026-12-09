#pragma once

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine
{

// Monster spawner with a tile entity.
class BlockMobSpawner : public BlockContainer
{
    friend class Block;
protected:
    BlockMobSpawner(int i, int j);

public:
    TileEntity* getBlockEntity() override;

    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    bool isOpaqueCube() override;
    void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1) override;
};

} // namespace RevisionEngine
