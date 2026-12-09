#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

class EnchantmentArrowFire : public Enchantment
{
public:
    EnchantmentArrowFire(int i, int j);

    int getMinEnchantability(int) const override;
    int getMaxEnchantability(int) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
