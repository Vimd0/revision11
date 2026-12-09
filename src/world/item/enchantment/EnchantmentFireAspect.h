#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Fire Aspect enchantment: ignites attacked entities.
class EnchantmentFireAspect : public Enchantment
{
public:
    EnchantmentFireAspect(int i, int j);

    int getMinEnchantability(int i) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
