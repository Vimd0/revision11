#include "entity/EntityDamageSource.h"

#include "entity/Entity.h"

namespace RevisionEngine
{

EntityDamageSource::EntityDamageSource(const std::string& s, Entity* entity) : DamageSource(s), damageSourceEntity(entity)
{
}

Entity* EntityDamageSource::getEntity()
{
    return damageSourceEntity;
}

} // namespace RevisionEngine
