#include "world/level/block/BlockJukeBox.h"

#include "world/entity/item/EntityItem.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntityRecordPlayer.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockJukeBox::BlockJukeBox(int i, int j) : BlockContainer(i, j, Material::wood)
{
}

int BlockJukeBox::getBlockTextureFromSide(int i)
{
    return blockIndexInTexture + (i != 1 ? 0 : 1);
}

void BlockJukeBox::ejectRecord(World* world, int i, int j, int k, int l)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    TileEntityRecordPlayer* tileentityrecordplayer = static_cast<TileEntityRecordPlayer*>(world->getBlockTileEntity(i, j, k));
    if (tileentityrecordplayer == nullptr)
    {
        return;
    }
    tileentityrecordplayer->record = l;
    tileentityrecordplayer->onInventoryChanged();
    world->setBlockMetadataWithNotify(i, j, k, 1);
}

bool BlockJukeBox::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    (void)entityplayer;
    if (world->getBlockMetadata(i, j, k) == 0)
    {
        return false;
    }
    else
    {
        insertDisc(world, i, j, k);
        return true;
    }
}

void BlockJukeBox::insertDisc(World* world, int i, int j, int k)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    TileEntityRecordPlayer* tileentityrecordplayer = static_cast<TileEntityRecordPlayer*>(world->getBlockTileEntity(i, j, k));
    if (tileentityrecordplayer == nullptr)
    {
        return;
    }
    int l = tileentityrecordplayer->record;
    if (l == 0)
    {
        return;
    }
    else
    {
        world->playAuxSFX(1005, i, j, k, 0);
        world->playRecord("", "", i, j, k);
        tileentityrecordplayer->record = 0;
        tileentityrecordplayer->onInventoryChanged();
        world->setBlockMetadataWithNotify(i, j, k, 0);
        int i1 = l;
        float f = 0.7f;
        double d = (double)(world->rand->nextFloat() * f) + (double)(1.0f - f) * 0.5;
        double d1 = (double)(world->rand->nextFloat() * f) + (double)(1.0f - f) * 0.20000000000000001 + 0.59999999999999998;
        double d2 = (double)(world->rand->nextFloat() * f) + (double)(1.0f - f) * 0.5;
        EntityItem* entityitem = new EntityItem(world, (double)i + d, (double)j + d1, (double)k + d2, new ItemStack(i1, 1, 0));
        entityitem->delayBeforeCanPickup = 10;
        world->spawnEntityInWorld(entityitem);
    }
}

void BlockJukeBox::onBlockRemoval(World* world, int i, int j, int k)
{
    insertDisc(world, i, j, k);
    BlockContainer::onBlockRemoval(world, i, j, k);
}

void BlockJukeBox::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    (void)i1;
    if (world->multiplayerWorld)
    {
        return;
    }
    else
    {
        BlockContainer::dropBlockAsItemWithChance(world, i, j, k, l, f, 0);
    }
}

TileEntity* BlockJukeBox::getBlockEntity()
{
    return new TileEntityRecordPlayer();
}

} // namespace RevisionEngine
