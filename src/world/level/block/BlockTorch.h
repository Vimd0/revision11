#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class World;

// Torch that emits light.
class BlockTorch : public Block
{
    friend class Block;
public:
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onBlockPlaced(World* world, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    RevisionEngine::util::MovingObjectPosition* collisionRayTrace(World* world, int i, int j, int k, RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;

protected:
    BlockTorch(int i, int j);

private:
    bool canPlaceTorchOn(World* world, int i, int j, int k);
    bool dropTorchIfCantStay(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
