#include "world/entity/monster/EntitySnowmanBase.h"

namespace RevisionEngine
{

EntitySnowmanBase::EntitySnowmanBase(World* world) : EntityCreature(world)
{
}

void EntitySnowmanBase::fall(float f)
{
    (void)f;
}

void EntitySnowmanBase::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityCreature::writeEntityToNBT(nbttagcompound);
}

void EntitySnowmanBase::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityCreature::readEntityFromNBT(nbttagcompound);
}

std::string EntitySnowmanBase::getLivingSound()
{
    return "";
}

std::string EntitySnowmanBase::getHurtSound()
{
    return "";
}

std::string EntitySnowmanBase::getDeathSound()
{
    return "";
}

int EntitySnowmanBase::getTalkInterval()
{
    return 120;
}

bool EntitySnowmanBase::canDespawn()
{
    return false;
}

} // namespace RevisionEngine
