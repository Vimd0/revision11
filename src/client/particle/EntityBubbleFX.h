#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Bubble particle that floats upward through water.
class EntityBubbleFX : public EntityFX
{
public:
    EntityBubbleFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    void onUpdate() override;
};

} // namespace RevisionEngine
