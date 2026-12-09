#pragma once

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine
{

class EntityPlayer;
class TileEntity;

// Jukebox that plays music discs.
class BlockJukeBox : public BlockContainer
{
    friend class Block;
public:
    BlockJukeBox(int i, int j);

    int getBlockTextureFromSide(int i) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void ejectRecord(World* world, int i, int j, int k, int l);
    void insertDisc(World* world, int i, int j, int k);
    void onBlockRemoval(World* world, int i, int j, int k) override;
    void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1) override;
    TileEntity* getBlockEntity() override;
};

} // namespace RevisionEngine
