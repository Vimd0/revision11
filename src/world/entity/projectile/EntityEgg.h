#pragma once

#include "world/entity/projectile/EntityThrowable.h"

namespace RevisionEngine::util
{
class MovingObjectPosition;
}

namespace RevisionEngine
{

// Throwable with throwable ballistics; deals a token 0 damage on entity hits
// and has a 1-in-8 chance of hatching a chick when it smashes into a block.
class EntityEgg : public EntityThrowable
{
public:
    EntityEgg(World* world);
    EntityEgg(World* world, EntityLiving* entityliving);
    EntityEgg(World* world, double d, double d1, double d2);

    const std::string getEntityString() override;
    std::string getEntityTexture() override;
    float getShadowSize() override;

protected:
    void onThrowableCollision(RevisionEngine::util::MovingObjectPosition* movingobjectposition) override;
};

} // namespace RevisionEngine
