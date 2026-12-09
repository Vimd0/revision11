#pragma once

#include "world/item/enchantment/IEnchantmentModifier.h"

namespace RevisionEngine
{

class DamageSource;

// Sums armor protection enchantments into a damage value.
class EnchantmentModifierDamage : public IEnchantmentModifier
{
public:
    EnchantmentModifierDamage();

    void calculateModifier(const Enchantment& enchantment, int i) override;

    int damageModifier;
    DamageSource* damageSource;
};

} // namespace RevisionEngine
