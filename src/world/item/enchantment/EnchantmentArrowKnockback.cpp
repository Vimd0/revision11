#include "world/item/enchantment/EnchantmentArrowKnockback.h"

namespace RevisionEngine
{

EnchantmentArrowKnockback::EnchantmentArrowKnockback(int i, int j) : Enchantment(i, j, EnumEnchantmentType::bow)
{
    setName("arrowKnockback");
}

int EnchantmentArrowKnockback::getMinEnchantability(int i) const
{
    return 12 + (i - 1) * 20;
}

int EnchantmentArrowKnockback::getMaxEnchantability(int i) const
{
    return getMinEnchantability(i) + 25;
}

int EnchantmentArrowKnockback::getMaxLevel() const
{
    return 2;
}

} // namespace RevisionEngine
