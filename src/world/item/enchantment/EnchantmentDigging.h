#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Efficiency enchantment: faster block breaking.
class EnchantmentDigging : public Enchantment
{
public:
    EnchantmentDigging(int i, int j);

    int getMinEnchantability(int i) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
