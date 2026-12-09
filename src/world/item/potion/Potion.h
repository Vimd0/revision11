#pragma once

#include <array>
#include <string>

namespace RevisionEngine
{

class EntityLiving;
class PotionEffect;

// Potion registry: ids, colors and effect behavior.
class Potion
{
public:
    Potion(int id, bool isBadEffect, int liquidColor);

    virtual ~Potion() = default;

    static std::array<Potion*, 32> potionTypes;

    static Potion* field_35676_b;
    static Potion* moveSpeed;
    static Potion* moveSlowdown;
    static Potion* digSpeed;
    static Potion* digSlowdown;
    static Potion* damageBoost;
    static Potion* heal;
    static Potion* harm;
    static Potion* jump;
    static Potion* confusion;
    static Potion* regeneration;
    static Potion* resistance;
    static Potion* fireResistance;
    static Potion* waterBreathing;
    static Potion* invisibility;
    static Potion* blindness;
    static Potion* nightVision;
    static Potion* hunger;
    static Potion* weakness;
    static Potion* poison;
    static Potion* field_35688_v;
    static Potion* field_35687_w;
    static Potion* field_35697_x;
    static Potion* field_35696_y;
    static Potion* field_35695_z;
    static Potion* field_35667_A;
    static Potion* field_35668_B;
    static Potion* field_35669_C;
    static Potion* field_35663_D;
    static Potion* field_35664_E;
    static Potion* field_35665_F;
    static Potion* field_35666_G;

    int getId() const;

    virtual bool isInstant() const;
    virtual bool isReady(int duration, int amplifier) const;
    virtual void performEffect(EntityLiving* entityliving, int i);
    virtual void affectEntity(EntityLiving* entityliving, EntityLiving* entityliving1, int i, double d);

    Potion* setPotionName(const std::string& name);
    Potion* setIconIndex(int i, int j);
    Potion* func_40614_a(double value);
    Potion* func_40616_h();

    const std::string& getName() const;
    bool hasStatusIcon() const;
    int getStatusIconIndex() const;
    bool getIsBadEffect() const;
    double func_40610_g() const;
    bool func_40612_i() const;
    int getLiquidColor() const;

    static std::string func_40620_a(const PotionEffect& effect);

    const int id;

private:
    std::string name;
    int statusIconIndex;
    const bool isBadEffect;
    double field_40624_L;
    bool field_40625_M;
    const int liquidColor;
};

} // namespace RevisionEngine
