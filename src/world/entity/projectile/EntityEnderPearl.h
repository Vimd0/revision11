#pragma once

#include "world/entity/projectile/EntityThrowable.h"

namespace RevisionEngine::util
{
class MovingObjectPosition;
}

namespace RevisionEngine
{

// Throwable with throwable ballistics; wherever it lands, the thrower
// is warped to the impact point at the cost of 5 damage.
class EntityEnderPearl : public EntityThrowable
{
public:
    EntityEnderPearl(World* world);
    EntityEnderPearl(World* world, EntityLiving* entityliving);
    EntityEnderPearl(World* world, double x, double y, double z);

    const std::string getEntityString() override;
    std::string getEntityTexture() override;
    float getShadowSize() override;

protected:
    // An ender pearl passes straight through the border continuation layer.
    bool collidesWithBorderContinuation() const override { return false; }
    void onThrowableCollision(RevisionEngine::util::MovingObjectPosition* movingobjectposition) override;
};

} // namespace RevisionEngine
