#pragma once

#include <vector>

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine::util
{
class AxisAlignedBB;
class Random;
}

namespace RevisionEngine
{

class Entity;
class EntityPlayer;
class IBlockAccess;
class TileEntity;
class World;

// End portal that teleports the player to the End.
class BlockEndPortal : public BlockContainer
{
    friend class Block;
public:
    static bool bossDefeated;

    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    void getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    void onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    int getRenderType() override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    TileEntity* getBlockEntity() override;

protected:
    BlockEndPortal(int i, Material* material);
};

} // namespace RevisionEngine
