#pragma once

#include <vector>

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class AxisAlignedBB;
class EntityPlayer;
class TileEntity;
class World;

// Brewing stand that brews potions.
class BlockBrewingStand : public BlockContainer
{
    friend class Block;
public:
    BlockBrewingStand(int i);

    bool isOpaqueCube() override;
    int getRenderType() override;
    bool renderAsNormalBlock() override;
    void setBlockBoundsForItemRender() override;
    void getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;
    TileEntity* getBlockEntity() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;

private:
    RevisionEngine::util::Random* field_40214_a;
};

} // namespace RevisionEngine
