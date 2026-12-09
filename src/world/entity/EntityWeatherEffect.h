#pragma once

#include "world/entity/Entity.h"

namespace RevisionEngine
{

class World;

// Base class for short-lived weather effects.
class EntityWeatherEffect : public Entity
{
public:
    EntityWeatherEffect(World* world);
};

} // namespace RevisionEngine

