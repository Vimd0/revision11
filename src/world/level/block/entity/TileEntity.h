#pragma once

#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class Block;
class World;

// Base tile entity with tick, save and render hooks.
class TileEntity
{
public:
    World* worldObj;
    int xCoord;
    int yCoord;
    int zCoord;
    int blockMetadata;
    Block* blockType;

    TileEntity();

    virtual ~TileEntity() = default;

    virtual void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound);
    virtual void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound);
    virtual void updateEntity();
    static TileEntity* createAndLoadEntity(RevisionEngine::nbt::NBTTagCompound* nbttagcompound);
    virtual int getBlockMetadata();
    virtual void onInventoryChanged();
    double getDistanceFrom(double d, double d1, double d2);
    Block* getBlockType();
    bool isInvalid();
    virtual void invalidate();
    void validate();
    virtual void onTileEntityPowered(int i, int j);
    virtual void updateContainingBlockInfo();

protected:
    bool tileEntityInvalid;
};

} // namespace RevisionEngine
