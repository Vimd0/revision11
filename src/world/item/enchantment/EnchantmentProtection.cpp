#include "world/item/enchantment/EnchantmentProtection.h"

#include "world/entity/DamageSource.h"

namespace RevisionEngine
{
namespace
{

const char* const protectionName[] = {"all", "fire", "fall", "explosion", "projectile"};
const int baseEnchantability[] = {1, 10, 5, 5, 3};
const int levelEnchantability[] = {16, 8, 6, 8, 6};
const int thresholdEnchantability[] = {20, 12, 10, 12, 15};

} // namespace

EnchantmentProtection::EnchantmentProtection(int i, int j, int k) : Enchantment(i, j, EnumEnchantmentType::armor), protectionType(k)
{
    if (k == 2)
    {
        type = EnumEnchantmentType::armor_feet;
    }
}

int EnchantmentProtection::getMinEnchantability(int i) const
{
    return baseEnchantability[protectionType] + (i - 1) * levelEnchantability[protectionType];
}

int EnchantmentProtection::getMaxEnchantability(int i) const
{
    return getMinEnchantability(i) + thresholdEnchantability[protectionType];
}

int EnchantmentProtection::getMaxLevel() const
{
    return 4;
}

std::string EnchantmentProtection::getName() const
{
    return std::string("enchantment.protect.") + protectionName[protectionType];
}

bool EnchantmentProtection::canApplyTogether(const Enchantment& enchantment) const
{
    const EnchantmentProtection* enchantmentProtection = dynamic_cast<const EnchantmentProtection*>(&enchantment);
    if (enchantmentProtection != nullptr)
    {
        if (enchantmentProtection->protectionType == protectionType)
        {
            return false;
        }
        return protectionType == 2 || enchantmentProtection->protectionType == 2;
    }
    return Enchantment::canApplyTogether(enchantment);
}

int EnchantmentProtection::calcModifierDamage(int i, const DamageSource& damagesource) const
{
    if (damagesource.canHarmInCreative())
    {
        return 0;
    }
    const int j = (6 + i * i) / 2;
    if (protectionType == 0)
    {
        return j;
    }
    if (protectionType == 1 && damagesource.fireDamage())
    {
        return j;
    }
    if (protectionType == 2 && &damagesource == DamageSource::fall)
    {
        return j * 2;
    }
    if (protectionType == 3 && &damagesource == DamageSource::explosion)
    {
        return j;
    }
    if (protectionType == 4 && damagesource.isProjectile())
    {
        return j;
    }
    return 0;
}

} // namespace RevisionEngine
