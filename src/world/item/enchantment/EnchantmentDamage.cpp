#include "world/item/enchantment/EnchantmentDamage.h"

#include "world/entity/EntityLiving.h"

namespace RevisionEngine
{
namespace
{

const char* const protectionName[] = {"all", "undead", "arthropods"};
const int baseEnchantability[] = {1, 5, 5};
const int levelEnchantability[] = {16, 8, 8};
const int thresholdEnchantability[] = {20, 20, 20};

} // namespace

EnchantmentDamage::EnchantmentDamage(int i, int j, int k) : Enchantment(i, j, EnumEnchantmentType::weapon), damageType(k)
{
}

int EnchantmentDamage::getMinEnchantability(int i) const
{
    return baseEnchantability[damageType] + (i - 1) * levelEnchantability[damageType];
}

int EnchantmentDamage::getMaxEnchantability(int i) const
{
    return getMinEnchantability(i) + thresholdEnchantability[damageType];
}

int EnchantmentDamage::getMaxLevel() const
{
    return 5;
}

int EnchantmentDamage::calcModifierLiving(int i, const EntityLiving& entityliving) const
{
    if (damageType == 0)
    {
        return i * 3;
    }
    if (damageType == 1 && entityliving.getCreatureAttribute() == EnumCreatureAttribute::undead)
    {
        return i * 4;
    }
    if (damageType == 2 && entityliving.getCreatureAttribute() == EnumCreatureAttribute::arthropod)
    {
        return i * 4;
    }
    else
    {
        return 0;
    }
}

std::string EnchantmentDamage::getName() const
{
    return std::string("enchantment.damage.") + protectionName[damageType];
}

bool EnchantmentDamage::canApplyTogether(const Enchantment& enchantment) const
{
    return dynamic_cast<const EnchantmentDamage*>(&enchantment) == nullptr;
}

} // namespace RevisionEngine
