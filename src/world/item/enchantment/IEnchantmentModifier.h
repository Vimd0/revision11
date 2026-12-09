#pragma once

namespace RevisionEngine
{

class Enchantment;

// Interface for an enchantment effect that adds to a value.
class IEnchantmentModifier
{
public:
    virtual ~IEnchantmentModifier() = default;
    virtual void calculateModifier(const Enchantment& enchantment, int i) = 0;
};

} // namespace RevisionEngine
