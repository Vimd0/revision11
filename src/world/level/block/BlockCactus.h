#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Cactus that grows on sand and hurts entities.
class BlockCactus : public Block
{
    friend class Block;
public:
    BlockCactus(int i, int j);

    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    RevisionEngine::util::AxisAlignedBB* getSelectedBoundingBoxFromPool(World* world, int i, int j, int k) override;
    int getBlockTextureFromSide(int i) override;
    bool renderAsNormalBlock() override;
    bool isOpaqueCube() override;
    int getRenderType() override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    bool canBlockStay(World* world, int i, int j, int k) override;
    void onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity) override;
};

} // namespace RevisionEngine
