#pragma once

#include "world/level/block/Block.h"
#include "world/entity/EnumMobType.h"

namespace RevisionEngine
{

// Pressure plate that powers redstone under weight.
class BlockPressurePlate : public Block
{
    friend class Block;
public:
    int tickRate() override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    void setBlockBoundsForItemRender() override;
    bool canProvidePower() override;
    int getMobilityFlag() override;
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    virtual void onBlockAdded(World* world, int i, int j, int k) override;
    virtual void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    virtual void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    virtual void onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity) override;
    virtual void onBlockRemoval(World* world, int i, int j, int k) override;
    virtual void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    virtual bool isPoweringTo(World* world, int i, int j, int k, int l) override;
    virtual bool isIndirectlyPoweringTo(World* world, int i, int j, int k, int l) override;

protected:
    BlockPressurePlate(int i, int j, EnumMobType enummobtype, Material* material);
    virtual const char* getClickSound() const;

private:
    void setStateIfMobInteractsWithPlate(World* world, int i, int j, int k);
    EnumMobType triggerMobType;
};

} // namespace RevisionEngine
