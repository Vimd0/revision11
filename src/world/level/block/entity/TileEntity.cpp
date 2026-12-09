#include "world/level/block/entity/TileEntity.h"

#include "world/level/block/Block.h"
#include "world/level/block/entity/TileEntityBrewingStand.h"
#include "world/level/block/entity/TileEntityChest.h"
#include "world/level/block/entity/TileEntityDispenser.h"
#include "world/level/block/entity/TileEntityEnchantmentTable.h"
#include "world/level/block/entity/TileEntityEndPortal.h"
#include "world/level/block/entity/TileEntityFurnace.h"
#include "world/level/block/entity/TileEntityMobSpawner.h"
#include "world/level/block/entity/TileEntityNetherReactor.h"
#include "world/level/block/entity/TileEntityNote.h"
#include "world/level/block/entity/TileEntityPiston.h"
#include "world/level/block/entity/TileEntityRecordPlayer.h"
#include "world/level/block/entity/TileEntitySign.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"

#include <stdexcept>

namespace RevisionEngine
{

TileEntity::TileEntity() : worldObj(nullptr), xCoord(0), yCoord(0), zCoord(0), blockMetadata(-1), blockType(nullptr), tileEntityInvalid(false)
{
}

void TileEntity::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    xCoord = nbttagcompound->getInteger("x");
    yCoord = nbttagcompound->getInteger("y");
    zCoord = nbttagcompound->getInteger("z");
}

void TileEntity::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setInteger("x", xCoord);
    nbttagcompound->setInteger("y", yCoord);
    nbttagcompound->setInteger("z", zCoord);
}

void TileEntity::updateEntity()
{
}

TileEntity* TileEntity::createAndLoadEntity(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    std::string s = nbttagcompound->getString("id");
    TileEntity* tileentity = nullptr;
    if (s == "Chest")
    {
        tileentity = new TileEntityChest();
    }
    else if (s == "Furnace")
    {
        tileentity = new TileEntityFurnace();
    }
    else if (s == "Trap")
    {
        tileentity = new TileEntityDispenser();
    }
    else if (s == "Cauldron")
    {
        tileentity = new TileEntityBrewingStand();
    }
    else if (s == "EnchantTable")
    {
        tileentity = new TileEntityEnchantmentTable();
    }
    else if (s == "Music")
    {
        tileentity = new TileEntityNote();
    }
    else if (s == "NetherReactor")
    {
        tileentity = new TileEntityNetherReactor();
    }
    else if (s == "RecordPlayer")
    {
        tileentity = new TileEntityRecordPlayer();
    }
    else if (s == "MobSpawner")
    {
        tileentity = new TileEntityMobSpawner();
    }
    else if (s == "Sign")
    {
        tileentity = new TileEntitySign();
    }
    else if (s == "Piston")
    {
        tileentity = new TileEntityPiston();
    }
    else if (s == "Airportal")
    {
        tileentity = new TileEntityEndPortal();
    }
    if (tileentity != nullptr)
    {
        tileentity->readFromNBT(nbttagcompound);
    }
    return tileentity;
}

int TileEntity::getBlockMetadata()
{
    if (blockMetadata == -1)
    {
        blockMetadata = worldObj->getBlockMetadata(xCoord, yCoord, zCoord);
    }
    return blockMetadata;
}

void TileEntity::onInventoryChanged()
{
    if (worldObj != nullptr)
    {
        blockMetadata = worldObj->getBlockMetadata(xCoord, yCoord, zCoord);
        worldObj->updateTileEntityChunkAndDoNothing(xCoord, yCoord, zCoord, this);
    }
}

double TileEntity::getDistanceFrom(double d, double d1, double d2)
{
    double d3 = (static_cast<double>(xCoord) + 0.5) - d;
    double d4 = (static_cast<double>(yCoord) + 0.5) - d1;
    double d5 = (static_cast<double>(zCoord) + 0.5) - d2;
    return d3 * d3 + d4 * d4 + d5 * d5;
}

Block* TileEntity::getBlockType()
{
    if (blockType == nullptr)
    {
        blockType = Block::blocksList[worldObj->getBlockId(xCoord, yCoord, zCoord)];
    }
    return blockType;
}

bool TileEntity::isInvalid()
{
    return tileEntityInvalid;
}

void TileEntity::invalidate()
{
    tileEntityInvalid = true;
}

void TileEntity::validate()
{
    tileEntityInvalid = false;
}

void TileEntity::onTileEntityPowered(int i, int j)
{
    (void)i;
    (void)j;
}

void TileEntity::updateContainingBlockInfo()
{
    blockType = nullptr;
    blockMetadata = -1;
}

} // namespace RevisionEngine
