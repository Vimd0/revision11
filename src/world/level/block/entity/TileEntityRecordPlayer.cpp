#include "world/level/block/entity/TileEntityRecordPlayer.h"

#include "nbt/NBTTagCompound.h"

namespace RevisionEngine
{

TileEntityRecordPlayer::TileEntityRecordPlayer() : record(0)
{
}

void TileEntityRecordPlayer::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    TileEntity::readFromNBT(nbttagcompound);
    record = nbttagcompound->getInteger("Record");
}

void TileEntityRecordPlayer::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "RecordPlayer");
    TileEntity::writeToNBT(nbttagcompound);
    if (record > 0)
    {
        nbttagcompound->setInteger("Record", record);
    }
}

} // namespace RevisionEngine
