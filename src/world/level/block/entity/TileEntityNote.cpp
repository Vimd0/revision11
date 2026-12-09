#include "world/level/block/entity/TileEntityNote.h"

#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"

namespace RevisionEngine
{

TileEntityNote::TileEntityNote() : note(0), previousRedstoneState(false)
{
}

void TileEntityNote::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "Music");
    TileEntity::writeToNBT(nbttagcompound);
    nbttagcompound->setByte("note", note);
}

void TileEntityNote::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    TileEntity::readFromNBT(nbttagcompound);
    note = nbttagcompound->getByte("note");
    if (note < 0)
    {
        note = 0;
    }
    if (note > 24)
    {
        note = 24;
    }
}

void TileEntityNote::changePitch()
{
    note = static_cast<int8_t>((note + 1) % 25);
    onInventoryChanged();
}

void TileEntityNote::triggerNote(World* world, int i, int j, int k)
{
    if (world->getBlockMaterial(i, j + 1, k) != Material::air)
    {
        return;
    }
    Material* material = world->getBlockMaterial(i, j - 1, k);
    int byte0 = 0;
    if (material == Material::rock)
    {
        byte0 = 1;
    }
    if (material == Material::sand)
    {
        byte0 = 2;
    }
    if (material == Material::glass)
    {
        byte0 = 3;
    }
    if (material == Material::wood)
    {
        byte0 = 4;
    }
    world->playNoteAt(i, j, k, byte0, note);
}

} // namespace RevisionEngine
