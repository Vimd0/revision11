#include "world/entity/EntityWaterMob.h"

#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityWaterMob::EntityWaterMob(World* world) : EntityCreature(world)
{
}

bool EntityWaterMob::canBreatheUnderwater()
{
    return true;
}

void EntityWaterMob::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityCreature::writeEntityToNBT(nbttagcompound);
}

void EntityWaterMob::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityCreature::readEntityFromNBT(nbttagcompound);
}

bool EntityWaterMob::getCanSpawnHere()
{
    return worldObj->checkIfAABBIsClear(boundingBox);
}

int EntityWaterMob::getTalkInterval()
{
    return 120;
}

bool EntityWaterMob::canDespawn()
{
    return true;
}

int EntityWaterMob::getExperiencePoints(EntityPlayer* entityplayer)
{
    (void)entityplayer;
    return 1 + worldObj->rand->nextInt(3);
}

} // namespace RevisionEngine
