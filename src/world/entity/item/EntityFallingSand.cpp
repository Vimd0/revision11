#include "world/entity/item/EntityFallingSand.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockPistonMoving.h"
#include "world/level/block/BlockSand.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityFallingSand::EntityFallingSand(World* world, double x, double y, double z, int blockID) : Entity(world), blockID(blockID), metadata(0), fallTime(0)
{
    preventEntitySpawning = true;
    setSize(0.98f, 0.98f);
    yOffset = height / 2.0f;
    setPosition(x, y, z);
    motionX = 0.0;
    motionY = 0.0;
    motionZ = 0.0;
    prevPosX = x;
    prevPosY = y;
    prevPosZ = z;
}

EntityFallingSand::EntityFallingSand(World* world, double x, double y, double z, int blockID, int metadata) : Entity(world), blockID(blockID), metadata(metadata), fallTime(0)
{
    preventEntitySpawning = true;
    setSize(0.98f, 0.98f);
    yOffset = height / 2.0f;
    setPosition(x, y, z);
    motionX = 0.0;
    motionY = 0.0;
    motionZ = 0.0;
    prevPosX = x;
    prevPosY = y;
    prevPosZ = z;
}

const std::string EntityFallingSand::getEntityString()
{
    return "FallingSand";
}

void EntityFallingSand::entityInit()
{
}

bool EntityFallingSand::canTriggerWalking()
{
    return false;
}

void EntityFallingSand::onUpdate()
{
    if (blockID == 0)
    {
        setEntityDead();
        return;
    }
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    fallTime++;
    motionY -= 0.04;
    moveEntity(motionX, motionY, motionZ);
    motionX *= 0.98;
    motionY *= 0.98;
    motionZ *= 0.98;
    int i = MathHelper::floor_double(posX);
    int j = MathHelper::floor_double(posY);
    int k = MathHelper::floor_double(posZ);
    if (fallTime == 1 && worldObj->getBlockId(i, j, k) == blockID)
    {
        worldObj->setBlockWithNotify(i, j, k, 0);
    }
    else if (!worldObj->multiplayerWorld && fallTime == 1)
    {
        setEntityDead();
    }
    if (onGround)
    {
        motionX *= 0.7;
        motionZ *= 0.7;
        motionY *= -0.5;
        doBlockCollisions();
    }
    else if (fallTime > 100 && !worldObj->multiplayerWorld)
    {
        dropItem(blockID, 1);
        setEntityDead();
    }
}

void EntityFallingSand::doBlockCollisions()
{
    int i = MathHelper::floor_double(posX);
    int j = MathHelper::floor_double(posY);
    int k = MathHelper::floor_double(posZ);
    if (worldObj->getBlockId(i, j, k) != Block::pistonMoving->blockID)
    {
        setEntityDead();
        if ((!worldObj->canBlockBePlacedAt(blockID, i, j, k, true, metadata) || BlockSand::fallInstantly || !worldObj->setBlockWithNotify(i, j, k, blockID)) && !worldObj->multiplayerWorld)
        {
            dropItem(blockID, 1);
        }
    }
}

bool EntityFallingSand::canBeCollidedWith()
{
    return !isDead;
}

float EntityFallingSand::getShadowSize()
{
    return 0.0f;
}

int EntityFallingSand::getBlockID() const
{
    return blockID;
}

void EntityFallingSand::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setInteger("TileID", blockID);
    nbttagcompound->setInteger("TileMetadata", metadata);
}

void EntityFallingSand::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    blockID = nbttagcompound->getInteger("TileID");
    metadata = nbttagcompound->getInteger("TileMetadata");
}

} // namespace RevisionEngine
