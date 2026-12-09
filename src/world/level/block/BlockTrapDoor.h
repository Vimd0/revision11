#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class EntityPlayer;
class IBlockAccess;
class World;

// Trapdoor that opens by hand or redstone.
class BlockTrapDoor : public Block
{
    friend class Block;
public:
    static bool isTrapdoorOpen(int i);

    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    RevisionEngine::util::AxisAlignedBB* getSelectedBoundingBoxFromPool(World* world, int i, int j, int k) override;
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    void setBlockBoundsForItemRender() override;
    void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    virtual void onPoweredBlockChange(World* world, int i, int j, int k, bool flag);
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    RevisionEngine::util::MovingObjectPosition* collisionRayTrace(World* world, int i, int j, int k, RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1) override;
    void onBlockPlaced(World* world, int i, int j, int k, int l) override;
    bool canPlaceBlockOnSide(World* world, int i, int j, int k, int l) override;

    virtual void setBlockBoundsForBlockRender(int i);

protected:
    BlockTrapDoor(int i, Material* material);

private:
    static bool func_41052_f(int i);
};

} // namespace RevisionEngine
