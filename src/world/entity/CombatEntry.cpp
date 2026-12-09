#include "world/entity/CombatEntry.h"

#include "world/entity/DamageSource.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"

namespace RevisionEngine
{

CombatEntry::CombatEntry(DamageSource* damageSourceIn, int tickIn, int healthBeforeIn, int damageAmountIn, const std::string& fallLocationIn, float fallDistanceIn) : damageSource(damageSourceIn), tick(tickIn), healthBefore(healthBeforeIn), damageAmount(damageAmountIn), fallLocation(fallLocationIn), fallDistance(fallDistanceIn)
{
}

DamageSource* CombatEntry::getDamageSource() const
{
    return damageSource;
}

int CombatEntry::getDamageAmount() const
{
    // Java CombatEntry.func_94563_c returns the damage amount field.
    return damageAmount;
}

int CombatEntry::getHealthBefore() const
{
    return healthBefore;
}

bool CombatEntry::isCombatHazard() const
{
    // Java CombatEntry.func_94559_f: the damage source has an EntityLiving attacker.
    Entity* entity = damageSource->getEntity();
    return dynamic_cast<EntityLiving*>(entity) != nullptr;
}

std::string CombatEntry::getFallLocation() const
{
    return fallLocation;
}

std::string CombatEntry::getAttackerName() const
{
    // Java CombatEntry.func_94558_h: the attacker's translated name, or null.
    Entity* attacker = damageSource->getEntity();
    EntityLiving* living = dynamic_cast<EntityLiving*>(attacker);
    return living != nullptr ? living->getTranslatedEntityName() : std::string();
}

float CombatEntry::getFallDistance() const
{
    // Java CombatEntry.func_94561_i: void damage reports an infinite fall.
    return damageSource == DamageSource::outOfWorld ? 3.4028235e38f : fallDistance;
}

} // namespace RevisionEngine
