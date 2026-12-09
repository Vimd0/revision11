#pragma once

#include "world/entity/EntityLiving.h"

namespace RevisionEngine
{

// For flying mobs (ghast, slime's airborne cousin): ignores fall damage and
// reimplements moveEntityWithHeading without the gravity + ladder handling of
// EntityLiving. The Java moveEntityWithHeading recomputes the ground friction
// block twice; that quirk is preserved.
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

