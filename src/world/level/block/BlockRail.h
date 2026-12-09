#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class World;

// Rail that guides minecarts.
class BlockRail : public Block
{
    friend class Block;
public:
    static bool isRailBlock(int i);
    static bool isRailBlockAt(World* world, int i, int j, int k);

    BlockRail(int i, int j, bool flag);

    virtual bool getIsPowered();
    bool isOpaqueCube() override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int getMobilityFlag() override;

    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual RevisionEngine::util::MovingObjectPosition* collisionRayTrace(World* world, int i, int j, int k, RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1) override;
    virtual void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    virtual bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    virtual void onBlockAdded(World* world, int i, int j, int k) override;
    virtual void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;

    static bool isPoweredBlockRail(BlockRail* blockrail);

private:
    void refreshTrackShape(World* world, int i, int j, int k, bool flag);
    bool isNeighborRailPowered(World* world, int i, int j, int k, int l, bool flag, int i1);
    bool isRailPassingPower(World* world, int i, int j, int k, bool flag, int l, int i1);
    const bool isPowered;
};

} // namespace RevisionEngine
