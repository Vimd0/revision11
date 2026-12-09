#include "world/item/enchantment/EnchantmentArrowDamage.h"

namespace RevisionEngine
{

EnchantmentArrowDamage::EnchantmentArrowDamage(int i, int j) : Enchantment(i, j, EnumEnchantmentType::bow)
{
    setName("arrowDamage");
}

int EnchantmentArrowDamage::getMinEnchantability(int i) const
{
    return 1 + (i - 1) * 10;
}

int EnchantmentArrowDamage::getMaxEnchantability(int i) const
{
    return getMinEnchantability(i) + 15;
}

int EnchantmentArrowDamage::getMaxLevel() const
{
    return 5;
}

} // namespace RevisionEngine
