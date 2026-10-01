#include "entity/EntityDamageSource.h"

#include "entity/Entity.h"
#include "entity/EntityLiving.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "common/StatCollector.h"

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
