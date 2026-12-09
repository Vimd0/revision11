#include "world/entity/DragonPart.h"

#include "world/entity/monster/EntityDragonBase.h"

namespace RevisionEngine
{

DragonPart::DragonPart(EntityDragonBase* entitydragonbase, const char* s, float f, float f1) : Entity(entitydragonbase->worldObj), entityDragonObj(entitydragonbase), name(s)
{
    setSize(f, f1);
}

void DragonPart::entityInit()
{
}

void DragonPart::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    (void)nbttagcompound;
}

void DragonPart::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    (void)nbttagcompound;
}

bool DragonPart::canBeCollidedWith()
{
    return true;
}

bool DragonPart::attackEntityFrom(DamageSource* damagesource, int i)
{
    return entityDragonObj->attackEntityFromPart(this, damagesource, i);
}

bool DragonPart::isEntityEqual(Entity* entity)
{
    return this == entity || reinterpret_cast<Entity*>(entityDragonObj) == entity;
}

} // namespace RevisionEngine
