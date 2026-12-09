#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Aqua Affinity enchantment: normal mining speed underwater.
class EnchantmentWaterWorker : public Enchantment
{
public:
    EnchantmentWaterWorker(int i, int j);

    int getMinEnchantability(int) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
};

} // namespace RevisionEngine
