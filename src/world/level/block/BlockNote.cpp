#include "world/level/block/BlockNote.h"

#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntityNote.h"
#include "world/level/World.h"

#include <cmath>
#include <string>

namespace RevisionEngine
{

BlockNote::BlockNote(int i) : BlockContainer(i, 74, Material::wood)
{
}

int BlockNote::getBlockTextureFromSide(int i)
{
    (void)i;
    return blockIndexInTexture;
}

void BlockNote::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    if (l > 0)
    {
        bool flag = world->isBlockIndirectlyGettingPowered(i, j, k);
        TileEntityNote* tileentitynote = (TileEntityNote*)world->getBlockTileEntity(i, j, k);
        if (tileentitynote != nullptr && tileentitynote->previousRedstoneState != flag)
        {
            if (flag)
            {
                tileentitynote->triggerNote(world, i, j, k);
            }
            tileentitynote->previousRedstoneState = flag;
        }
    }
}

bool BlockNote::blockActivated(World* world, int i, int j, int k, EntityPlayer*)
{
    if (world->multiplayerWorld)
    {
        return true;
    }
    TileEntityNote* tileentitynote = (TileEntityNote*)world->getBlockTileEntity(i, j, k);
    if (tileentitynote != nullptr)
    {
        tileentitynote->changePitch();
        tileentitynote->triggerNote(world, i, j, k);
    }
    return true;
}

void BlockNote::onBlockClicked(World* world, int i, int j, int k, EntityPlayer*)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    TileEntityNote* tileentitynote = (TileEntityNote*)world->getBlockTileEntity(i, j, k);
    if (tileentitynote != nullptr)
    {
        tileentitynote->triggerNote(world, i, j, k);
    }
}

TileEntity* BlockNote::getBlockEntity()
{
    return new TileEntityNote();
}

void BlockNote::powerBlock(World* world, int i, int j, int k, int l, int i1)
{
    float f = (float)std::pow(2.0, (double)(i1 - 12) / 12.0);
    std::string s = "harp";
    if (l == 1)
    {
        s = "bd";
    }
    if (l == 2)
    {
        s = "snare";
    }
    if (l == 3)
    {
        s = "hat";
    }
    if (l == 4)
    {
        s = "bassattack";
    }
    world->playSoundEffect((double)i + 0.5, (double)j + 0.5, (double)k + 0.5, std::string("note.") + s, 3.0f, f);
    world->spawnParticle("note", (double)i + 0.5, (double)j + 1.2, (double)k + 0.5, (double)i1 / 24.0, 0.0, 0.0);
}

} // namespace RevisionEngine
