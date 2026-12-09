#pragma once

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class EntityLiving;
class IBlockAccess;
class TileEntity;
class World;

// Chest that opens its container screen.
class BlockChest : public BlockContainer
{
    friend class Block;
public:
    BlockChest(int i);

    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    int getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    int getBlockTextureFromSide(int i) override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    void onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving) override;
    void unifyAdjacentChests(World* world, int i, int j, int k);
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    TileEntity* getBlockEntity() override;

private:
    bool isThereANeighborChest(World* world, int i, int j, int k);
    RevisionEngine::util::Random* random;
};

} // namespace RevisionEngine
