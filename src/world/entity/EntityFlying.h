#pragma once

#include "world/entity/EntityLiving.h"

namespace RevisionEngine
{

// Flying mobs ignore fall damage and move without EntityLiving's gravity and
// ladder handling. The Java double ground-friction lookup is preserved.
class EntityFlying : public EntityLiving
{
public:
    EntityFlying(World* world);

    void moveEntityWithHeading(float f, float f1) override;
    bool isOnLadder() override;

protected:
    void fall(float f) override;
};

} // namespace RevisionEngine

