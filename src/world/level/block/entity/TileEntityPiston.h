#pragma once

#include "world/level/block/entity/TileEntity.h"

#include <vector>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class Entity;

// Piston tile entity that animates a moving block.
class TileEntityPiston : public TileEntity
{
public:
    TileEntityPiston();
    TileEntityPiston(int i, int j, int k, bool flag, bool flag1);

    int getStoredBlockID();
    int getBlockMetadata() override;
    bool isExtending();
    int getPistonOrientation();
    bool func_31012_k();
    float func_31008_a(float f);
    float func_31017_b(float f);
    float func_31014_c(float f);
    float func_31013_d(float f);
    void clearPistonTileEntity();
    void updateEntity() override;
    void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;

private:
    void func_31010_a(float f, float f1);

    static std::vector<Entity*> field_31018_m;
    int storedBlockID;
    int storedMetadata;
    int storedOrientation;
    bool extending;
    bool field_31023_j;
    float progress;
    float lastProgress;
};

} // namespace RevisionEngine

