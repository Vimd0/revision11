#include "world/item/potion/PotionHealth.h"

namespace RevisionEngine
{

PotionHealth::PotionHealth(int id, bool isBadEffect, int liquidColor) : Potion(id, isBadEffect, liquidColor)
{
}

bool PotionHealth::isInstant() const
{
    return true;
}

bool PotionHealth::isReady(int duration, int) const
{
    return duration >= 1;
}

} // namespace RevisionEngine
