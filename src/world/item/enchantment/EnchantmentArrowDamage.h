#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

class EnchantmentArrowDamage : public Enchantment
{
public:
    EnchantmentArrowDamage(int i, int j);

    int getMinEnchantability(int i) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
