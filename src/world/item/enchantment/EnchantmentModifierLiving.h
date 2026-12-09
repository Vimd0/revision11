#pragma once

#include "world/item/enchantment/IEnchantmentModifier.h"

namespace RevisionEngine
{

class EntityLiving;

class EnchantmentModifierLiving : public IEnchantmentModifier
{
public:
    EnchantmentModifierLiving();

    void calculateModifier(const Enchantment& enchantment, int i) override;

    int livingModifier;
    EntityLiving* entityLiving;
};

} // namespace RevisionEngine
