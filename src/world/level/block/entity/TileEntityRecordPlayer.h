#pragma once

#include "world/level/block/entity/TileEntity.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class TileEntityRecordPlayer : public TileEntity
{
public:
    int record;

    TileEntityRecordPlayer();

    void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
};

} // namespace RevisionEngine
