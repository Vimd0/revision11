#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Silk Touch enchantment: blocks drop themselves.
class EnchantmentUntouching : public Enchantment
{
public:
    EnchantmentUntouching(int i, int j);

    int getMinEnchantability(int) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
    bool canApplyTogether(const Enchantment& enchantment) const override;
};

} // namespace RevisionEngine
