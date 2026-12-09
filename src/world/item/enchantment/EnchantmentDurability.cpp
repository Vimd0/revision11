#include "world/item/enchantment/EnchantmentDurability.h"

namespace RevisionEngine
{

EnchantmentDurability::EnchantmentDurability(int i, int j) : Enchantment(i, j, EnumEnchantmentType::digger)
{
    setName("durability");
}

int EnchantmentDurability::getMinEnchantability(int i) const
{
    return 5 + (i - 1) * 10;
}

int EnchantmentDurability::getMaxEnchantability(int i) const
{
    return Enchantment::getMinEnchantability(i) + 50;
}

int EnchantmentDurability::getMaxLevel() const
{
    return 3;
}

} // namespace RevisionEngine
