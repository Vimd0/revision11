#pragma once

#include "world/level/block/Block.h"

#include <vector>

namespace RevisionEngine::util
{
class AxisAlignedBB;
}

namespace RevisionEngine
{

// Piston base that moves blocks when powered.
class BlockPistonBase : public Block
{
    friend class Block;
public:
    BlockPistonBase(int i, int j, bool flag);

    int func_31040_i();
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getRenderType() override;
    bool isOpaqueCube() override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    void setBlockBoundsForItemRender() override;
    void getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist) override;
    bool renderAsNormalBlock() override;
    void powerBlock(World* world, int i, int j, int k, int l, int i1) override;

    static int getOrientation(int i);
    static bool isExtended(int i);

private:
    void updatePistonState(World* world, int i, int j, int k);
    bool isIndirectlyPowered(World* world, int i, int j, int k, int l);
    bool tryExtend(World* world, int i, int j, int k, int l);
    static int determineOrientation(World* world, int i, int j, int k, EntityLiving* entityliving);
    static bool canPushBlock(int i, World* world, int j, int k, int l, bool flag);
    static bool canExtend(World* world, int i, int j, int k, int l);

    bool isSticky;
    static bool ignoreUpdates;
};

} // namespace RevisionEngine