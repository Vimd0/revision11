#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Stairs with an orientation and a shape.
class BlockStairs : public Block
{
    friend class Block;
public:
    BlockStairs(int i, Block* block);
    BlockStairs(int i, Block* block, int metadata);

    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    int getRenderBlockPass() override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getBlockTextureFromSide(int i) override;
    int tickRate() override;
    bool isCollidable() override;
    bool canCollideCheck(int i, bool flag) override;
    int getMixedBrightnessForBlock(IBlockAccess* iblockaccess, int i, int j, int k) override;
    float getBlockBrightness(IBlockAccess* iblockaccess, int i, int j, int k) override;
    virtual void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    virtual void getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist) override;
    virtual void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    virtual void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    virtual void onBlockDestroyedByPlayer(World* world, int i, int j, int k, int l) override;
    virtual float getExplosionResistance(Entity* entity) override;
    virtual RevisionEngine::util::AxisAlignedBB* getSelectedBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual void velocityToAddToEntity(World* world, int i, int j, int k, Entity* entity, RevisionEngine::util::Vec3D* vec3d) override;
    virtual bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    virtual void onBlockAdded(World* world, int i, int j, int k) override;
    virtual void onBlockRemoval(World* world, int i, int j, int k) override;
    virtual void onEntityWalking(World* world, int i, int j, int k, Entity* entity) override;
    virtual void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    virtual bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    virtual void onBlockDestroyedByExplosion(World* world, int i, int j, int k) override;
    virtual void onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving) override;

private:
    Block* modelBlock;
    int modelBlockMetadata;
};

} // namespace RevisionEngine
