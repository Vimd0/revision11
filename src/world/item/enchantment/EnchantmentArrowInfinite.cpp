#include "world/item/enchantment/EnchantmentArrowInfinite.h"

namespace RevisionEngine
{

EnchantmentArrowInfinite::EnchantmentArrowInfinite(int i, int j) : Enchantment(i, j, EnumEnchantmentType::bow)
{
    setName("arrowInfinite");
}

int EnchantmentArrowInfinite::getMinEnchantability(int) const
{
    return 20;
}

int EnchantmentArrowInfinite::getMaxEnchantability(int) const
{
    return 50;
}

int EnchantmentArrowInfinite::getMaxLevel() const
{
    return 1;
}

} // namespace RevisionEngine
