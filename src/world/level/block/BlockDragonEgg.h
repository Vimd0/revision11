#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class EntityPlayer;

// Dragon egg that teleports when hit.
class BlockDragonEgg : public Block
{
    friend class Block;
public:
    BlockDragonEgg(int i, int j);

    void onBlockAdded(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    int tickRate() override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;

private:
    void fallIfPossible(World* world, int i, int j, int k);
    void teleportNearby(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
