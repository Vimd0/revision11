#pragma once

#include "world/entity/projectile/EntityThrowable.h"

namespace RevisionEngine::util
{
class MovingObjectPosition;
}

namespace RevisionEngine
{

// Throwable with heavier gravity that bursts into experience orbs on impact.
class EntityExpBottle : public EntityThrowable
{
public:
    EntityExpBottle(World* world);
    EntityExpBottle(World* world, EntityLiving* entityliving);
    EntityExpBottle(World* world, double d, double d1, double d2);

protected:
    float func_40077_c() override;
    float func_40074_d() override;
    float func_40075_e() override;
    // An experience bottle passes straight through the border continuation layer.
    bool collidesWithBorderContinuation() const override { return false; }
    void onThrowableCollision(RevisionEngine::util::MovingObjectPosition* movingobjectposition) override;
};

} // namespace RevisionEngine
