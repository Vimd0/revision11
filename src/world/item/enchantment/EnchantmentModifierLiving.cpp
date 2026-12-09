#include "world/item/enchantment/EnchantmentModifierLiving.h"

#include "world/item/enchantment/Enchantment.h"
#include "world/entity/EntityLiving.h"

namespace RevisionEngine
{

EnchantmentModifierLiving::EnchantmentModifierLiving() : livingModifier(0), entityLiving(nullptr)
{
}

void EnchantmentModifierLiving::calculateModifier(const Enchantment& enchantment, int i)
{
    livingModifier += enchantment.calcModifierLiving(i, *entityLiving);
}

} // namespace RevisionEngine
