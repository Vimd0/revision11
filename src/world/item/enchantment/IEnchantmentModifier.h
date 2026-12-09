#pragma once

namespace RevisionEngine
{

class Enchantment;

class IEnchantmentModifier
{
public:
    virtual ~IEnchantmentModifier() = default;
    virtual void calculateModifier(const Enchantment& enchantment, int i) = 0;
};

} // namespace RevisionEngine
