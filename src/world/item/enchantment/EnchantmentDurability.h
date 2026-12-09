#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Unbreaking enchantment: a chance to skip durability loss.
class EnchantmentDurability : public Enchantment
{
public:
    EnchantmentDurability(int i, int j);

    int getMinEnchantability(int i) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
