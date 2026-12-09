#pragma once

#include "world/entity/EntityDamageSource.h"

#include <string>

namespace RevisionEngine
{

class Entity;
class EntityLiving;
// Indirect hit, such as an arrow: reports the projectile and its owner.
class EntityDamageSourceIndirect : public EntityDamageSource
{
public:
    EntityDamageSourceIndirect(const std::string& s, Entity* entity, Entity* entity1);

    Entity* getSourceOfDamage() override;
    Entity* getEntity() override;
    std::string getDeathMessage(EntityLiving* entityLiving) override; // Java: the projectile's thrower is named, not the projectile itself.

private:
    Entity* damageSourceProjectile;
};

} // namespace RevisionEngine

