#include "world/item/enchantment/EnchantmentUntouching.h"

namespace RevisionEngine
{

EnchantmentUntouching::EnchantmentUntouching(int i, int j) : Enchantment(i, j, EnumEnchantmentType::digger)
{
    setName("untouching");
}

int EnchantmentUntouching::getMinEnchantability(int) const
{
    return 25;
}

int EnchantmentUntouching::getMaxEnchantability(int i) const
{
    return Enchantment::getMinEnchantability(i) + 50;
}

int EnchantmentUntouching::getMaxLevel() const
{
    return 1;
}

bool EnchantmentUntouching::canApplyTogether(const Enchantment& enchantment) const
{
    return Enchantment::canApplyTogether(enchantment) && enchantment.effectId != Enchantment::fortune->effectId;
}

} // namespace RevisionEngine
