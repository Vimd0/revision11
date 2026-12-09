#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Base fluid block with level and flow logic.
class BlockFluid : public Block
{
    friend class Block;
public:
    static float getFluidHeightPercent(int i);
    static double func_293_a(IBlockAccess* iblockaccess, int i, int j, int k, Material* material);

    int getBlockColor() override;
    int colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int getMixedBrightnessForBlock(IBlockAccess* iblockaccess, int i, int j, int k) override;
    float getBlockBrightness(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int getBlockTextureFromSide(int i) override;
    bool renderAsNormalBlock() override;
    bool isOpaqueCube() override;
    bool canCollideCheck(int i, bool flag) override;
    int getRenderType() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int tickRate() override;
    int getRenderBlockPass() override;
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    bool getIsBlockSolid(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    void velocityToAddToEntity(World* world, int i, int j, int k, Entity* entity, RevisionEngine::util::Vec3D* vec3d) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;

protected:
    BlockFluid(int i, Material* material);
    int getFlowDecay(World* world, int i, int j, int k);
    int getEffectiveFlowDecay(IBlockAccess* iblockaccess, int i, int j, int k);
    void triggerLavaMixEffects(World* world, int i, int j, int k);

private:
    RevisionEngine::util::Vec3D* getFlowVector(IBlockAccess* iblockaccess, int i, int j, int k);
    void checkForHarden(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
