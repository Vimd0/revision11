#pragma once

#include "enchantment/Enchantment.h"
#include "common/WeightedRandomChoice.h"

namespace RevisionEngine
{

class EnchantmentData : public WeightedRandomChoice
{
public:
    EnchantmentData(Enchantment* enchantment, int i) : WeightedRandomChoice(enchantment->getWeight()), enchantmentobj(enchantment), enchantmentLevel(i)
    {
    }

    Enchantment* const enchantmentobj;
    const int enchantmentLevel;
};

} // namespace RevisionEngine
