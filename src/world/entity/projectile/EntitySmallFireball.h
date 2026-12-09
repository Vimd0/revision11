#pragma once

#include "world/entity/projectile/EntityFireball.h"

namespace RevisionEngine
{

class DamageSource;
class EntityLiving;

// small fireball. On an entity hit it deals 5 fire damage and sets fire; on a
// block impact it places fire. It cannot be collided with or damaged.
class EntitySmallFireball : public EntityFireball
{
public:
    EntitySmallFireball(World* world);
    EntitySmallFireball(World* world, double x, double y, double z, double motX, double motY, double motZ);
    EntitySmallFireball(World* world, EntityLiving* shootingEntity, double d, double d1, double d2);

    const std::string getEntityString() override;
    bool attackEntityFrom(DamageSource* ds, int amount) override;
    bool canBeCollidedWith() override;

protected:
    void onFireballImpact(RevisionEngine::util::MovingObjectPosition* movingobjectposition) override;
};

} // namespace RevisionEngine

