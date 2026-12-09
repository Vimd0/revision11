#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Flame enchantment: arrows set targets on fire.
class EnchantmentArrowFire : public Enchantment
{
public:
    EnchantmentArrowFire(int i, int j);

    int getMinEnchantability(int) const override;
    int getMaxEnchantability(int) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
