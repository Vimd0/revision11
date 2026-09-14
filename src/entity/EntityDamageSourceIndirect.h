#pragma once

#include "entity/EntityDamageSource.h"

#include <string>

namespace RevisionEngine
{

class Entity;
class EntityDamageSourceIndirect : public EntityDamageSource
{
public:
    EntityDamageSourceIndirect(const std::string& s, Entity* entity, Entity* entity1);

    Entity* getSourceOfDamage() override;
    Entity* getEntity() override;

private:
    Entity* damageSourceProjectile;
};

} // namespace RevisionEngine

