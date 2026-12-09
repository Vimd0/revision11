#pragma once

#include "world/item/potion/Potion.h"

namespace RevisionEngine
{

class PotionHealth : public Potion
{
public:
    PotionHealth(int id, bool isBadEffect, int liquidColor);

    bool isInstant() const override;
    bool isReady(int duration, int amplifier) const override;
};

} // namespace RevisionEngine
