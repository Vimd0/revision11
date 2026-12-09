#pragma once

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

// Furnace that smelts items.
class BlockFurnace : public BlockContainer
{
    friend class Block;
public:
    static bool keepFurnaceInventory;

    BlockFurnace(int i, bool flag);

    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    TileEntity* getBlockEntity() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    int getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    int getBlockTextureFromSide(int i) override;
    void onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;
    static void updateFurnaceBlockState(bool flag, World* world, int i, int j, int k);

private:
    void setDefaultDirection(World* world, int i, int j, int k);
    RevisionEngine::util::Random* furnaceRand;
    const bool isActive;
};

} // namespace RevisionEngine
