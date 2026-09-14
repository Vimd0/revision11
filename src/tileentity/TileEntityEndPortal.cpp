#include "tileentity/TileEntityEndPortal.h"

#include "nbt/NBTTagCompound.h"

namespace RevisionEngine
{

TileEntityEndPortal::TileEntityEndPortal()
{
}

void TileEntityEndPortal::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "Airportal");
    TileEntity::writeToNBT(nbttagcompound);
}

} // namespace RevisionEngine

