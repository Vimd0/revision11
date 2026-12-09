#include "world/item/enchantment/EnchantmentModifierDamage.h"

#include "world/entity/DamageSource.h"
#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

EnchantmentModifierDamage::EnchantmentModifierDamage() : damageModifier(0), damageSource(nullptr)
    {
}

void EnchantmentModifierDamage::calculateModifier(const Enchantment& enchantment, int i)
{
    damageModifier += enchantment.calcModifierDamage(i, *damageSource);
}

} // namespace RevisionEngine
