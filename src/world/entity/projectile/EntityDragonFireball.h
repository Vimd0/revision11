#pragma once

#include "world/entity/projectile/EntityFireball.h"

namespace RevisionEngine
{

// Console dragon fireball: a small, non-burning projectile whose impact
// releases a dragon-breath splash instead of an explosion.
class EntityDragonFireball : public EntityFireball
{
public:
    explicit EntityDragonFireball(World* world);
    EntityDragonFireball(World* world, double x, double y, double z, double motX, double motY, double motZ);
    EntityDragonFireball(World* world, EntityLiving* shootingEntity, double d, double d1, double d2);

    const std::string getEntityString() override;
    bool attackEntityFrom(DamageSource* damagesource, int amount) override;
    float getCollisionBorderSize() override;

    std::string getTrailParticleName() const override;
    bool shouldBurn() const override;

protected:
    void onFireballImpact(RevisionEngine::util::MovingObjectPosition* movingobjectposition) override;
};

} // namespace RevisionEngine
