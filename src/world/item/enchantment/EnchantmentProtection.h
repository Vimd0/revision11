#pragma once

#include "world/item/enchantment/Enchantment.h"

namespace RevisionEngine
{

class DamageSource;

// Protection, fire, blast and projectile protection.
class EnchantmentProtection : public Enchantment
{
public:
    EnchantmentProtection(int i, int j, int k);

    int getMinEnchantability(int i) const override;
    int getMaxEnchantability(int i) const override;
    int getMaxLevel() const override;
    std::string getName() const override;
    bool canApplyTogether(const Enchantment& enchantment) const override;
    int calcModifierDamage(int i, const DamageSource& damagesource) const override;

    const int protectionType;
};

} // namespace RevisionEngine
