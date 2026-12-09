#pragma once

#include "world/item/enchantment/EnumEnchantmentType.h"

#include <array>
#include <string>

namespace RevisionEngine
{

class DamageSource;
class EntityLiving;

// Base enchantment: id, weight, level range and targets.
class Enchantment
{
public:
    static std::array<Enchantment*, 256> enchantmentsList;

    static Enchantment* protection;
    static Enchantment* fireProtection;
    static Enchantment* featherFalling;
    static Enchantment* blastProtection;
    static Enchantment* projectileProtection;
    static Enchantment* respiration;
    static Enchantment* aquaAffinity;
    static Enchantment* sharpness;
    static Enchantment* smite;
    static Enchantment* baneOfArthropods;
    static Enchantment* knockback;
    static Enchantment* fireAspect;
    static Enchantment* looting;
    static Enchantment* efficiency;
    static Enchantment* silkTouch;
    static Enchantment* unbreaking;
    static Enchantment* fortune;
    static Enchantment* field_46045_s;
    static Enchantment* field_46044_t;
    static Enchantment* field_46043_u;
    static Enchantment* field_46042_v;

    virtual ~Enchantment() = default;

    virtual int getWeight() const;
    virtual int getMinLevel() const;
    virtual int getMaxLevel() const;
    virtual int getMinEnchantability(int i) const;
    virtual int getMaxEnchantability(int i) const;
    virtual bool canApplyTogether(const Enchantment& enchantment) const;
    virtual int calcModifierDamage(int i, const DamageSource& damagesource) const;
    virtual int calcModifierLiving(int i, const EntityLiving& entityliving) const;

    Enchantment* setName(const std::string& s);
    virtual std::string getName() const;
    virtual std::string getTranslatedName(int i) const;

    const int effectId;
    EnumEnchantmentType type;

protected:
    Enchantment(int i, int j, EnumEnchantmentType enumenchantmenttype);

    std::string name;

private:
    const int weight;
};

} // namespace RevisionEngine
