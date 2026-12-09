#pragma once

#include "world/item/potion/Potion.h"

namespace RevisionEngine
{

// Instant Health and Instant Harm potions.
class PotionHealth : public Potion
{
public:
    PotionHealth(int id, bool isBadEffect, int liquidColor);

    bool isInstant() const override;
    bool isReady(int duration, int amplifier) const override;
};

} // namespace RevisionEngine
