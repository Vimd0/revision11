#include "world/item/enchantment/EnchantmentKnockback.h"

namespace RevisionEngine
{

EnchantmentKnockback::EnchantmentKnockback(int i, int j) : Enchantment(i, j, EnumEnchantmentType::weapon)
{
    setName("knockback");
}

int EnchantmentKnockback::getMinEnchantability(int i) const
{
    return 5 + 20 * (i - 1);
}

int EnchantmentKnockback::getMaxEnchantability(int i) const
{
    return Enchantment::getMinEnchantability(i) + 50;
}

int EnchantmentKnockback::getMaxLevel() const
{
    return 2;
}

} // namespace RevisionEngine
