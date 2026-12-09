#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Farmland that supports crops and dries out.
class BlockFarmland : public Block
{
    friend class Block;
public:
    BlockFarmland(int i);

    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void func_43001_a(World* world, int i, int j, int k, Entity* entity, float f) override;
    void onEntityWalking(World* world, int i, int j, int k, Entity* entity) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;

private:
    bool isCropsNearby(World* world, int i, int j, int k);
    bool isWaterNearby(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
