#pragma once

#include "world/item/potion/Potion.h"

#include <string>

namespace RevisionEngine
{

class EntityLiving;

// Active potion effect with id, duration and amplifier.
class PotionEffect
{
public:
    PotionEffect(int potionID, int duration, int amplifier);

    void combine(const PotionEffect& other);

    int getPotionID() const;
    int getDuration() const;
    int getAmplifier() const;

    bool onUpdate(EntityLiving* entityliving);
    void performEffect(EntityLiving* entityliving);

    std::string getEffectName() const;
    int hashCode() const;
    std::string toString() const;
    bool equals(const PotionEffect& other) const;

private:
    int deincrementDuration();

    int potionID;
    int duration;
    int amplifier;
};

} // namespace RevisionEngine
