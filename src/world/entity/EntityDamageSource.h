#pragma once

#include "world/entity/DamageSource.h"

#include <string>

namespace RevisionEngine
{

class Entity;
class EntityLiving;

// Damage source tied to the entity that dealt the hit.
class EntityDamageSource : public DamageSource
{
public:
    EntityDamageSource(const std::string& s, Entity* entity);

    Entity* getEntity() override;
    std::string getDeathMessage(EntityLiving* entityLiving) override; // Java: names the killer in "X was slain by Y" (and its .item variant).

protected:
    Entity* damageSourceEntity;
};

} // namespace RevisionEngine
