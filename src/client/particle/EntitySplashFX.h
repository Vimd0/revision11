#pragma once

#include "client/particle/EntityRainFX.h"

namespace RevisionEngine
{

// Water splash particle that falls back into the water.
class EntitySplashFX : public EntityRainFX
{
public:
    EntitySplashFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
};

} // namespace RevisionEngine
