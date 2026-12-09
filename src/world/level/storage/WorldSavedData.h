#pragma once

#include <string>

#include "nbt/NBTTagCompound.h"

namespace RevisionEngine
{

// Base class for data saved with a world under a named key.
class WorldSavedData
{
public:
    const std::string mapName;
    bool dirty;

    explicit WorldSavedData(const std::string& s) : mapName(s), dirty(false)
    {
    }

    virtual ~WorldSavedData() = default;

    virtual void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) = 0;

    virtual void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) = 0;

    void markDirty()
    {
        setDirty(true);
    }

    void setDirty(bool flag)
    {
        dirty = flag;
    }

    bool isDirty() const
    {
        return dirty;
    }
};

} // namespace RevisionEngine
