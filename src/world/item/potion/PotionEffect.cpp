#include "world/item/potion/PotionEffect.h"

#include <cstdio>
#include <sstream>

namespace RevisionEngine
{

PotionEffect::PotionEffect(int id, int duration, int amplifier) : potionID(id), duration(duration), amplifier(amplifier)
{
}

void PotionEffect::combine(const PotionEffect& other)
{
    if (potionID != other.potionID)
    {
        std::fprintf(stderr, "This method should only be called for matching effects!\n");
    }
    if (other.amplifier > amplifier)
    {
        amplifier = other.amplifier;
        duration = other.duration;
    }
    else if (other.amplifier == amplifier && duration < other.duration)
    {
        duration = other.duration;
    }
}

int PotionEffect::getPotionID() const
{
    return potionID;
}

int PotionEffect::getDuration() const
{
    return duration;
}

int PotionEffect::getAmplifier() const
{
    return amplifier;
}

bool PotionEffect::onUpdate(EntityLiving* entityliving)
{
    if (duration > 0)
    {
        if (Potion::potionTypes[static_cast<std::size_t>(potionID)]->isReady(duration, amplifier))
        {
            performEffect(entityliving);
        }
        deincrementDuration();
    }
    return duration > 0;
}

int PotionEffect::deincrementDuration()
{
    return --duration;
}

void PotionEffect::performEffect(EntityLiving* entityliving)
{
    if (duration > 0)
    {
        Potion::potionTypes[static_cast<std::size_t>(potionID)]->performEffect(entityliving, amplifier);
    }
}

std::string PotionEffect::getEffectName() const
{
    return Potion::potionTypes[static_cast<std::size_t>(potionID)]->getName();
}

int PotionEffect::hashCode() const
{
    return potionID;
}

std::string PotionEffect::toString() const
{
    std::ostringstream oss;
    if (getAmplifier() > 0)
    {
        oss << getEffectName() << " x " << (getAmplifier() + 1) << ", Duration: " << getDuration();
    }
    else
    {
        oss << getEffectName() << ", Duration: " << getDuration();
    }
    const std::string s = oss.str();
    if (Potion::potionTypes[static_cast<std::size_t>(potionID)]->func_40612_i())
    {
        return "(" + s + ")";
    }
    return s;
}

bool PotionEffect::equals(const PotionEffect& other) const
{
    return potionID == other.potionID && amplifier == other.amplifier && duration == other.duration;
}

} // namespace RevisionEngine
