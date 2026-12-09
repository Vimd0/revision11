#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

class EnchantmentLootBonus : public Enchantment
{
public:
    EnchantmentLootBonus(int i, int j, EnumEnchantmentType enumenchantmenttype);

    int getMinEnchantability(int i) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
    bool canApplyTogether(const Enchantment& enchantment) const override;
};

} // namespace RevisionEngine
