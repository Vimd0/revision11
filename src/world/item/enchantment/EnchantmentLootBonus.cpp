#include "world/item/enchantment/EnchantmentLootBonus.h"

namespace RevisionEngine
{

EnchantmentLootBonus::EnchantmentLootBonus(int i, int j, EnumEnchantmentType enumenchantmenttype) : Enchantment(i, j, enumenchantmenttype)
{
    setName("lootBonus");
    if (enumenchantmenttype == EnumEnchantmentType::digger)
    {
        setName("lootBonusDigger");
    }
}

int EnchantmentLootBonus::getMinEnchantability(int i) const
{
    return 20 + (i - 1) * 12;
}

int EnchantmentLootBonus::getMaxEnchantability(int i) const
{
    return Enchantment::getMinEnchantability(i) + 50;
}

int EnchantmentLootBonus::getMaxLevel() const
{
    return 3;
}

bool EnchantmentLootBonus::canApplyTogether(const Enchantment& enchantment) const
{
    return Enchantment::canApplyTogether(enchantment) && enchantment.effectId != Enchantment::silkTouch->effectId;
}

} // namespace RevisionEngine
