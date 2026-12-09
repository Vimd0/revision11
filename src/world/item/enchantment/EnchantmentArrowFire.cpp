#include "world/item/enchantment/EnchantmentArrowFire.h"

namespace RevisionEngine
{

EnchantmentArrowFire::EnchantmentArrowFire(int i, int j) : Enchantment(i, j, EnumEnchantmentType::bow)
{
    setName("arrowFire");
}

int EnchantmentArrowFire::getMinEnchantability(int) const
{
    return 20;
}

int EnchantmentArrowFire::getMaxEnchantability(int) const
{
    return 50;
}

int EnchantmentArrowFire::getMaxLevel() const
{
    return 1;
}

} // namespace RevisionEngine
