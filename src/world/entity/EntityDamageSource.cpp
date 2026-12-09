#include "world/entity/EntityDamageSource.h"

#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "locale/StatCollector.h"

namespace RevisionEngine
{

EntityDamageSource::EntityDamageSource(const std::string& s, Entity* entity) : DamageSource(s), damageSourceEntity(entity)
{
}

Entity* EntityDamageSource::getEntity()
{
    return damageSourceEntity;
}

std::string EntityDamageSource::getDeathMessage(EntityLiving* entityLiving)
{
    ItemStack* itemstack = dynamic_cast<EntityLiving*>(damageSourceEntity) != nullptr ? static_cast<EntityLiving*>(damageSourceEntity)->getHeldItem() : nullptr;
    const std::string baseKey = "death.attack." + damageType;
    const std::string itemKey = baseKey + ".item";
    if (itemstack != nullptr && itemstack->hasDisplayName() && StatCollector::canTranslate(itemKey))
    {
        return StatCollector::translateToLocalFormatted(itemKey, {entityLiving->getTranslatedEntityName(), damageSourceEntity->getTranslatedEntityName(), itemstack->getItem()->getItemDisplayName(itemstack)});
    }
    return StatCollector::translateToLocalFormatted(
        baseKey, {entityLiving->getTranslatedEntityName(), damageSourceEntity->getTranslatedEntityName()});
}

} // namespace RevisionEngine
