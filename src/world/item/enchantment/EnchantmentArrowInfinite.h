#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Infinity enchantment: arrows are not consumed.
class EnchantmentArrowInfinite : public Enchantment
{
public:
    EnchantmentArrowInfinite(int i, int j);

    int getMinEnchantability(int) const override;
    int getMaxEnchantability(int) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
