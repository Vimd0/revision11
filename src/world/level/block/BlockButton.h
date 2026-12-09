#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class World;
class IBlockAccess;

// Stone button that sends a short redstone pulse.
class BlockButton : public Block
{
    friend class Block;
public:
    BlockButton(int i, int j);
    BlockButton(int i, int j, bool arrowSensitive);

    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    int tickRate() override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    bool canPlaceBlockOnSide(World* world, int i, int j, int k, int l) override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onBlockPlaced(World* world, int i, int j, int k, int l) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;
    bool isPoweringTo(World* world, int i, int j, int k, int l) override;
    bool isIndirectlyPoweringTo(World* world, int i, int j, int k, int l) override;
    bool canProvidePower() override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void setBlockBoundsForItemRender() override;
    void onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity) override;

private:
    int getOrientation(World* world, int i, int j, int k);
    bool func_305_h(World* world, int i, int j, int k);
    void func_82535_o(World* world, int i, int j, int k);
    void func_82536_d(World* world, int i, int j, int k, int l);

protected:
    virtual const char* getClickSound() const;
    bool sensible;
};

} // namespace RevisionEngine
