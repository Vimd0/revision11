#pragma once

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine
{

class EntityPlayer;
class TileEntity;
class World;

// Nether reactor core that starts a reaction.
class BlockNetherReactor : public BlockContainer
{
    friend class Block;
public:
    BlockNetherReactor(int i, int j);

    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    TileEntity* getBlockEntity() override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;

    static void setPhase(World* world, int i, int j, int k, int phase);

private:
    bool canSpawnStartNetherReactor(World* world, int i, int j, int k, EntityPlayer* entityplayer);
    bool allPlayersCloseToReactor(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
