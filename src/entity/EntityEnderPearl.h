#pragma once

#include "entity/EntityThrowable.h"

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
    void onThrowableCollision(RevisionEngine::util::MovingObjectPosition* movingobjectposition) override;
};

} // namespace RevisionEngine
