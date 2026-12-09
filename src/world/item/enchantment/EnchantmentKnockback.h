#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Knockback enchantment: extra melee knockback.
class EnchantmentKnockback : public Enchantment
{
public:
    EnchantmentKnockback(int i, int j);

    int getMinEnchantability(int i) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
