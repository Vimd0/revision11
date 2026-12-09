#include "world/level/block/entity/TileEntitySign.h"

#include "nbt/NBTTagCompound.h"

#include <string>

namespace RevisionEngine
{

TileEntitySign::TileEntitySign() : signText{"", "", "", ""}, lineBeingEdited(-1), isEditable(true)
{
}

void TileEntitySign::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "Sign");
    TileEntity::writeToNBT(nbttagcompound);
    nbttagcompound->setString("Text1", signText[0]);
    nbttagcompound->setString("Text2", signText[1]);
    nbttagcompound->setString("Text3", signText[2]);
    nbttagcompound->setString("Text4", signText[3]);
}

void TileEntitySign::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    isEditable = false;
    TileEntity::readFromNBT(nbttagcompound);
    for (int i = 0; i < 4; i++)
    {
        signText[i] = nbttagcompound->getString("Text" + std::to_string(i + 1));
        if (signText[i].length() > 15)
        {
            signText[i] = signText[i].substr(0, 15);
        }
    }
}

} // namespace RevisionEngine

