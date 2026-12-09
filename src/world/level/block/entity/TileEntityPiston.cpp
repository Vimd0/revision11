#include "world/level/block/entity/TileEntityPiston.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockPistonMoving.h"
#include "world/entity/Entity.h"
#include "world/Facing.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

std::vector<Entity*> TileEntityPiston::field_31018_m;

TileEntityPiston::TileEntityPiston() : storedBlockID(0), storedMetadata(0), storedOrientation(0), extending(false), field_31023_j(false), progress(0.0f), lastProgress(0.0f)
{
}

TileEntityPiston::TileEntityPiston(int i, int j, int k, bool flag, bool flag1) : storedBlockID(i), storedMetadata(j), storedOrientation(k), extending(flag), field_31023_j(flag1), progress(0.0f), lastProgress(0.0f)
{
}

int TileEntityPiston::getStoredBlockID()
{
    return storedBlockID;
}

int TileEntityPiston::getBlockMetadata()
{
    return storedMetadata;
}

bool TileEntityPiston::isExtending()
{
    return extending;
}

int TileEntityPiston::getPistonOrientation()
{
    return storedOrientation;
}

bool TileEntityPiston::func_31012_k()
{
    return field_31023_j;
}

float TileEntityPiston::func_31008_a(float f)
{
    if (f > 1.0f)
    {
        f = 1.0f;
    }
    return lastProgress + (progress - lastProgress) * f;
}

float TileEntityPiston::func_31017_b(float f)
{
    if (extending)
    {
        return (func_31008_a(f) - 1.0f) * static_cast<float>(Facing::offsetsXForSide[storedOrientation]);
    }
    else
    {
        return (1.0f - func_31008_a(f)) * static_cast<float>(Facing::offsetsXForSide[storedOrientation]);
    }
}

float TileEntityPiston::func_31014_c(float f)
{
    if (extending)
    {
        return (func_31008_a(f) - 1.0f) * static_cast<float>(Facing::offsetsYForSide[storedOrientation]);
    }
    else
    {
        return (1.0f - func_31008_a(f)) * static_cast<float>(Facing::offsetsYForSide[storedOrientation]);
    }
}

float TileEntityPiston::func_31013_d(float f)
{
    if (extending)
    {
        return (func_31008_a(f) - 1.0f) * static_cast<float>(Facing::offsetsZForSide[storedOrientation]);
    }
    else
    {
        return (1.0f - func_31008_a(f)) * static_cast<float>(Facing::offsetsZForSide[storedOrientation]);
    }
}

void TileEntityPiston::func_31010_a(float f, float f1)
{
    if (!extending)
    {
        f--;
    }
    else
    {
        f = 1.0f - f;
    }
    RevisionEngine::util::AxisAlignedBB* axisalignedbb = Block::pistonMoving->getAxisAlignedBB(worldObj, xCoord, yCoord, zCoord, storedBlockID, f, storedOrientation);
    if (axisalignedbb != nullptr)
    {
        std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(nullptr, axisalignedbb);
        if (!list.empty())
        {
            field_31018_m.insert(field_31018_m.end(), list.begin(), list.end());
            for (Entity* entity : field_31018_m)
            {
                entity->moveEntity(f1 * static_cast<float>(Facing::offsetsXForSide[storedOrientation]), f1 * static_cast<float>(Facing::offsetsYForSide[storedOrientation]), f1 * static_cast<float>(Facing::offsetsZForSide[storedOrientation]));
            }
            field_31018_m.clear();
        }
    }
}

void TileEntityPiston::clearPistonTileEntity()
{
    if (lastProgress < 1.0f && worldObj != nullptr)
    {
        lastProgress = progress = 1.0f;
        worldObj->removeBlockTileEntity(xCoord, yCoord, zCoord);
        invalidate();
        if (worldObj->getBlockId(xCoord, yCoord, zCoord) == Block::pistonMoving->blockID)
        {
            worldObj->setBlockAndMetadataWithNotify(xCoord, yCoord, zCoord, storedBlockID, storedMetadata);
        }
    }
}

void TileEntityPiston::updateEntity()
{
    lastProgress = progress;
    if (lastProgress >= 1.0f)
    {
        func_31010_a(1.0f, 0.25f);
        worldObj->removeBlockTileEntity(xCoord, yCoord, zCoord);
        invalidate();
        if (worldObj->getBlockId(xCoord, yCoord, zCoord) == Block::pistonMoving->blockID)
        {
            worldObj->setBlockAndMetadataWithNotify(xCoord, yCoord, zCoord, storedBlockID, storedMetadata);
        }
        return;
    }
    progress += 0.5f;
    if (progress >= 1.0f)
    {
        progress = 1.0f;
    }
    if (extending)
    {
        func_31010_a(progress, (progress - lastProgress) + 0.0625f);
    }
}

void TileEntityPiston::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    TileEntity::readFromNBT(nbttagcompound);
    storedBlockID = nbttagcompound->getInteger("blockId");
    storedMetadata = nbttagcompound->getInteger("blockData");
    storedOrientation = nbttagcompound->getInteger("facing");
    lastProgress = progress = nbttagcompound->getFloat("progress");
    extending = nbttagcompound->getBoolean("extending");
}

void TileEntityPiston::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "Piston");
    TileEntity::writeToNBT(nbttagcompound);
    nbttagcompound->setInteger("blockId", storedBlockID);
    nbttagcompound->setInteger("blockData", storedMetadata);
    nbttagcompound->setInteger("facing", storedOrientation);
    nbttagcompound->setFloat("progress", lastProgress);
    nbttagcompound->setBoolean("extending", extending);
}

} // namespace RevisionEngine

