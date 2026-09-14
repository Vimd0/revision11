#include "entity/EntityDamageSourceIndirect.h"

#include "entity/Entity.h"

namespace RevisionEngine
{

EntityDamageSourceIndirect::EntityDamageSourceIndirect(const std::string& s, Entity* entity, Entity* entity1) : EntityDamageSource(s, entity), damageSourceProjectile(entity1)
{
}

Entity* EntityDamageSourceIndirect::getSourceOfDamage()
{
    return damageSourceEntity;
}

Entity* EntityDamageSourceIndirect::getEntity()
{
    return damageSourceProjectile;
}

} // namespace RevisionEngine
