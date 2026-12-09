#pragma once

#include "world/level/block/entity/TileEntity.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class World;

// Note block tile entity that stores its pitch.
class TileEntityNote : public TileEntity
{
public:
    int8_t note;
    bool previousRedstoneState;

    TileEntityNote();

    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void changePitch();
    void triggerNote(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
