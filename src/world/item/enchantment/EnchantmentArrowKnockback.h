#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Punch enchantment: extra arrow knockback.
class EnchantmentArrowKnockback : public Enchantment
{
public:
    EnchantmentArrowKnockback(int i, int j);

    int getMinEnchantability(int i) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
