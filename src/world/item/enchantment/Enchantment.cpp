#include "world/item/enchantment/Enchantment.h"

#include "world/item/enchantment/EnchantmentArrowDamage.h"
#include "world/item/enchantment/EnchantmentArrowFire.h"
#include "world/item/enchantment/EnchantmentArrowInfinite.h"
#include "world/item/enchantment/EnchantmentArrowKnockback.h"
#include "world/item/enchantment/EnchantmentDamage.h"
#include "world/item/enchantment/EnchantmentDigging.h"
#include "world/item/enchantment/EnchantmentDurability.h"
#include "world/item/enchantment/EnchantmentFireAspect.h"
#include "world/item/enchantment/EnchantmentKnockback.h"
#include "world/item/enchantment/EnchantmentLootBonus.h"
#include "world/item/enchantment/EnchantmentOxygen.h"
#include "world/item/enchantment/EnchantmentProtection.h"
#include "world/item/enchantment/EnchantmentUntouching.h"
#include "world/item/enchantment/EnchantmentWaterWorker.h"
#include "locale/StatCollector.h"

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

std::array<Enchantment*, 256> Enchantment::enchantmentsList{};

Enchantment* Enchantment::protection = new EnchantmentProtection(0, 10, 0);
Enchantment* Enchantment::fireProtection = new EnchantmentProtection(1, 5, 1);
Enchantment* Enchantment::featherFalling = new EnchantmentProtection(2, 5, 2);
Enchantment* Enchantment::blastProtection = new EnchantmentProtection(3, 2, 3);
Enchantment* Enchantment::projectileProtection = new EnchantmentProtection(4, 5, 4);
Enchantment* Enchantment::respiration = new EnchantmentOxygen(5, 2);
Enchantment* Enchantment::aquaAffinity = new EnchantmentWaterWorker(6, 2);
Enchantment* Enchantment::sharpness = new EnchantmentDamage(16, 10, 0);
Enchantment* Enchantment::smite = new EnchantmentDamage(17, 5, 1);
Enchantment* Enchantment::baneOfArthropods = new EnchantmentDamage(18, 5, 2);
Enchantment* Enchantment::knockback = new EnchantmentKnockback(19, 5);
Enchantment* Enchantment::fireAspect = new EnchantmentFireAspect(20, 2);
Enchantment* Enchantment::efficiency = new EnchantmentDigging(32, 10);
Enchantment* Enchantment::silkTouch = new EnchantmentUntouching(33, 1);
Enchantment* Enchantment::unbreaking = new EnchantmentDurability(34, 5);
Enchantment* Enchantment::field_46045_s = new EnchantmentArrowDamage(48, 10);
Enchantment* Enchantment::field_46044_t = new EnchantmentArrowKnockback(49, 2);
Enchantment* Enchantment::field_46043_u = new EnchantmentArrowFire(50, 2);
Enchantment* Enchantment::field_46042_v = new EnchantmentArrowInfinite(51, 1);
Enchantment* Enchantment::looting = new EnchantmentLootBonus(21, 2, EnumEnchantmentType::weapon);
Enchantment* Enchantment::fortune = new EnchantmentLootBonus(35, 2, EnumEnchantmentType::digger);

Enchantment::Enchantment(int i, int j, EnumEnchantmentType enumenchantmenttype) : effectId(i), type(enumenchantmenttype), name(), weight(j)
{
    if (enchantmentsList[static_cast<std::size_t>(effectId)] != nullptr)
    {
        throw std::invalid_argument("Duplicate enchantment id!");
    }
    enchantmentsList[static_cast<std::size_t>(effectId)] = this;
}

int Enchantment::getWeight() const
{
    return weight;
}

int Enchantment::getMinLevel() const
{
    return 1;
}

int Enchantment::getMaxLevel() const
{
    return 1;
}

int Enchantment::getMinEnchantability(int i) const
{
    return 1 + i * 10;
}

int Enchantment::getMaxEnchantability(int i) const
{
    return getMinEnchantability(i) + 5;
}

bool Enchantment::canApplyTogether(const Enchantment& enchantment) const
{
    return this != &enchantment;
}

int Enchantment::calcModifierDamage(int, const DamageSource&) const
{
    return 0;
}

int Enchantment::calcModifierLiving(int, const EntityLiving&) const
{
    return 0;
}

Enchantment* Enchantment::setName(const std::string& s)
{
    name = s;
    return this;
}

std::string Enchantment::getName() const
{
    return "enchantment." + name;
}

std::string Enchantment::getTranslatedName(int i) const
{
    const std::string s = StatCollector::translateToLocal(getName());
    return s + " " + StatCollector::translateToLocal("enchantment.level." + std::to_string(i));
}

} // namespace RevisionEngine
