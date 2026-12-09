#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Suspended particle used for water drips that hang and then fall.
class EntitySuspendFX : public EntityFX
{
public:
    EntitySuspendFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    void onUpdate() override;
};

} // namespace RevisionEngine
