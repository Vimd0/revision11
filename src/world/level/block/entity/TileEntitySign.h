#pragma once

#include "world/level/block/entity/TileEntity.h"

#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

// Sign tile entity that stores its text.
class TileEntitySign : public TileEntity
{
public:
    std::string signText[4];
    int lineBeingEdited;

    TileEntitySign();

    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;

private:
    bool isEditable;
};

} // namespace RevisionEngine

