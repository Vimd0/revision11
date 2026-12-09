#pragma once

#include "world/item/enchantment/Enchantment.h"
#include "util/weighted/WeightedRandomChoice.h"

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
