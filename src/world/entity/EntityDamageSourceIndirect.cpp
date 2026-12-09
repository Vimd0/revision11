#include "world/entity/EntityDamageSourceIndirect.h"

#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "locale/StatCollector.h"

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

std::string EntityDamageSourceIndirect::getDeathMessage(EntityLiving* entityLiving)
{
    const std::string killerName = damageSourceProjectile != nullptr ? damageSourceProjectile->getTranslatedEntityName() : damageSourceEntity->getTranslatedEntityName();
    ItemStack* itemstack = dynamic_cast<EntityLiving*>(damageSourceProjectile) != nullptr ? static_cast<EntityLiving*>(damageSourceProjectile)->getHeldItem() : nullptr;
    const std::string baseKey = "death.attack." + damageType;
    const std::string itemKey = baseKey + ".item";
    if (itemstack != nullptr && itemstack->hasDisplayName() && StatCollector::canTranslate(itemKey))
    {
        return StatCollector::translateToLocalFormatted(itemKey, {entityLiving->getTranslatedEntityName(), killerName, itemstack->getItem()->getItemDisplayName(itemstack)});
    }
    return StatCollector::translateToLocalFormatted(
        baseKey, {entityLiving->getTranslatedEntityName(), killerName});
}

} // namespace RevisionEngine
