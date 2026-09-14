#include "enchantment/EnchantmentModifierDamage.h"

#include "entity/DamageSource.h"
#include "enchantment/Enchantment.h"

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
