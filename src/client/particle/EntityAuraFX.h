#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Potion aura particle that rises and fades.
class EntityAuraFX : public EntityFX
{
public:
    EntityAuraFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    void onUpdate() override;
};

} // namespace RevisionEngine
