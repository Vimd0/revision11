#include "world/item/enchantment/EnchantmentOxygen.h"

namespace RevisionEngine
{

EnchantmentOxygen::EnchantmentOxygen(int i, int j) : Enchantment(i, j, EnumEnchantmentType::armor_head)
{
    setName("oxygen");
}

int EnchantmentOxygen::getMinEnchantability(int i) const
{
    return 10 * i;
}

int EnchantmentOxygen::getMaxEnchantability(int i) const
{
    return getMinEnchantability(i) + 30;
}

int EnchantmentOxygen::getMaxLevel() const
{
    return 3;
}

} // namespace RevisionEngine
