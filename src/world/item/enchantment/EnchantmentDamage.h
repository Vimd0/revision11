#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

// Sharpness, Smite and Bane of Arthropods damage bonus.
class EnchantmentDamage : public Enchantment
{
public:
    EnchantmentDamage(int i, int j, int k);

    int getMinEnchantability(int i) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
    int calcModifierLiving(int i, const EntityLiving& entityliving) const override;
    std::string getName() const override;
    bool canApplyTogether(const Enchantment& enchantment) const override;

    const int damageType;
};

} // namespace RevisionEngine
