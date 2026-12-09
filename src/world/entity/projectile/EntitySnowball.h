#pragma once

#include "world/entity/projectile/EntityThrowable.h"

namespace RevisionEngine::util
{
class MovingObjectPosition;
}

namespace RevisionEngine
{

// Snowball projectile that knocks back and hurts blazes.
class EntitySnowball : public EntityThrowable
{
public:
    EntitySnowball(World* world);
    EntitySnowball(World* world, EntityLiving* entityliving);
    EntitySnowball(World* world, double d, double d1, double d2);

    const std::string getEntityString() override;
    std::string getEntityTexture() override;
    float getShadowSize() override;

protected:
    void onThrowableCollision(RevisionEngine::util::MovingObjectPosition* movingobjectposition) override;
};

} // namespace RevisionEngine