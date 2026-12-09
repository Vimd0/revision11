#include "world/item/enchantment/EnchantmentDigging.h"

namespace RevisionEngine
{

EnchantmentDigging::EnchantmentDigging(int i, int j) : Enchantment(i, j, EnumEnchantmentType::digger)
{
    setName("digging");
}

int EnchantmentDigging::getMinEnchantability(int i) const
{
    return 1 + 15 * (i - 1);
}

int EnchantmentDigging::getMaxEnchantability(int i) const
{
    return Enchantment::getMinEnchantability(i) + 50;
}

int EnchantmentDigging::getMaxLevel() const
{
    return 5;
}

} // namespace RevisionEngine
