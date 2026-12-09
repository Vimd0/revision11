#include "world/item/enchantment/EnchantmentFireAspect.h"

namespace RevisionEngine
{

EnchantmentFireAspect::EnchantmentFireAspect(int i, int j) : Enchantment(i, j, EnumEnchantmentType::weapon)
{
    setName("fire");
}

int EnchantmentFireAspect::getMinEnchantability(int i) const
{
    return 10 + 20 * (i - 1);
}

int EnchantmentFireAspect::getMaxEnchantability(int i) const
{
    return Enchantment::getMinEnchantability(i) + 50;
}

int EnchantmentFireAspect::getMaxLevel() const
{
    return 2;
}

} // namespace RevisionEngine
