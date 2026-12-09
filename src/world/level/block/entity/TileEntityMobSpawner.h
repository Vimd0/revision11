#pragma once

#include <string>

#include "world/level/block/entity/TileEntity.h"

namespace RevisionEngine
{

class NBTTagCompound;

// Spawner tile entity that spawns mobs on a timer.
class TileEntityMobSpawner : public TileEntity
{
public:
    int delay;
    double yaw;
    double yaw2;

    TileEntityMobSpawner();

    std::string getMobID();
    void setMobID(const std::string& s);
    bool anyPlayerInRange();
    void updateEntity() override;
    void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;

private:
    void updateDelay();

    std::string mobID;
};

} // namespace RevisionEngine

