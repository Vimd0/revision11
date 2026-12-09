#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Door with two halves, a hinge side and an open state.
class BlockDoor : public Block
{
    friend class Block;
public:
    BlockDoor(int i, Material* material);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int getMobilityFlag() override;
    virtual RevisionEngine::util::AxisAlignedBB* getSelectedBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    virtual void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    virtual bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    virtual void onPoweredBlockChange(World* world, int i, int j, int k, bool flag);
    virtual void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    virtual RevisionEngine::util::MovingObjectPosition* collisionRayTrace(World* world, int i, int j, int k, RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1) override;
    virtual bool canPlaceBlockAt(World* world, int i, int j, int k) override;

    static bool isOpen(int i);

    virtual void setDoorRotation(int i);
    virtual int getState(int i);
};

} // namespace RevisionEngine
