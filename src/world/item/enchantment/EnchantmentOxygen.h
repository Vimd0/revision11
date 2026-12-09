#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Respiration enchantment: longer underwater breathing.
class EnchantmentOxygen : public Enchantment
{
public:
    EnchantmentOxygen(int i, int j);

    int getMinEnchantability(int i) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
