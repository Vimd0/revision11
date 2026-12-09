#pragma once

#include "world/level/block/entity/TileEntity.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class TileEntityEndPortal : public TileEntity
{
public:
    TileEntityEndPortal();
    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
};

} // namespace RevisionEngine

