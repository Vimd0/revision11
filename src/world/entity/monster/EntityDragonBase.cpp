#include "world/entity/monster/EntityDragonBase.h"

#include "world/entity/DamageSource.h"
#include "world/entity/DragonPart.h"

namespace RevisionEngine
{

EntityDragonBase::EntityDragonBase(World* world) : EntityLiving(world), maxHealth(100)
{
}

void EntityDragonBase::entityInit()
{
    EntityLiving::entityInit();
}

int EntityDragonBase::getMaxHealth()
{
    return maxHealth;
}

bool EntityDragonBase::attackEntityFromPart(DragonPart* dragonpart, DamageSource* damagesource, int i)
{
    (void)dragonpart;
    return attackEntityFrom(damagesource, i);
}

bool EntityDragonBase::attackEntityFrom(DamageSource* damagesource, int i)
{
    (void)damagesource;
    (void)i;
    return false;
}

bool EntityDragonBase::superAttackFrom(DamageSource* damagesource, int i)
{
    return EntityLiving::attackEntityFrom(damagesource, i);
}

} // namespace RevisionEngine

