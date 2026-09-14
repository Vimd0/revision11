#pragma once

#include "entity/DamageSource.h"

#include <string>

namespace RevisionEngine
{

class Entity;

class EntityDamageSource : public DamageSource
{
public:
    EntityDamageSource(const std::string& s, Entity* entity);

    Entity* getEntity() override;

protected:
    Entity* damageSourceEntity;
};

} // namespace RevisionEngine
