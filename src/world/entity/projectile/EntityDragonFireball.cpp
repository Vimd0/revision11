#include "world/entity/projectile/EntityDragonFireball.h"

#include "world/entity/DamageSource.h"
#include "world/entity/monster/EntityDragonBase.h"
#include "world/entity/EntityLiving.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MovingObjectPosition.h"
#include "util/Random.h"
#include "world/level/World.h"

#include <cmath>
#include <vector>

namespace RevisionEngine
{

namespace
{
const double DRAGON_FIREBALL_SPLASH_RANGE = 4.0;
}

EntityDragonFireball::EntityDragonFireball(World* world) : EntityFireball(world)
{
    setSize(5.0f / 16.0f, 5.0f / 16.0f);
}

EntityDragonFireball::EntityDragonFireball(World* world, double x, double y, double z, double motX, double motY, double motZ)
    : EntityFireball(world, x, y, z, motX, motY, motZ)
{
    setSize(5.0f / 16.0f, 5.0f / 16.0f);
}

EntityDragonFireball::EntityDragonFireball(World* world, EntityLiving* shootingEntity, double d, double d1, double d2)
    : EntityFireball(world, shootingEntity, d, d1, d2)
{
    setSize(5.0f / 16.0f, 5.0f / 16.0f);
}

const std::string EntityDragonFireball::getEntityString()
{
    return "DragonFireball";
}

bool EntityDragonFireball::attackEntityFrom(DamageSource* damagesource, int amount)
{
    (void)damagesource;
    (void)amount;
    return false;
}

float EntityDragonFireball::getCollisionBorderSize()
{
    return 0.3f;
}

std::string EntityDragonFireball::getTrailParticleName() const
{
    return "dragonbreath";
}

bool EntityDragonFireball::shouldBurn() const
{
    return false;
}

void EntityDragonFireball::onFireballImpact(RevisionEngine::util::MovingObjectPosition* movingobjectposition)
{
    if (worldObj->multiplayerWorld)
    {
        return;
    }

    RevisionEngine::util::AxisAlignedBB area(posX - DRAGON_FIREBALL_SPLASH_RANGE, posY - DRAGON_FIREBALL_SPLASH_RANGE / 2.0, posZ - DRAGON_FIREBALL_SPLASH_RANGE, posX + DRAGON_FIREBALL_SPLASH_RANGE, posY + DRAGON_FIREBALL_SPLASH_RANGE / 2.0, posZ + DRAGON_FIREBALL_SPLASH_RANGE);
    std::vector<Entity*>& entities = worldObj->getEntitiesWithinAABBExcludingEntity(this, &area);
    for (Entity* entity : entities)
    {
        EntityLiving* living = dynamic_cast<EntityLiving*>(entity);
        if (living == nullptr || dynamic_cast<EntityDragonBase*>(living) != nullptr)
        {
            continue;
        }
        double distanceSq = living->getDistanceSqToEntity(this);
        if (distanceSq >= DRAGON_FIREBALL_SPLASH_RANGE * DRAGON_FIREBALL_SPLASH_RANGE)
        {
            continue;
        }
        double scale = 1.0 - (std::sqrt(distanceSq) / DRAGON_FIREBALL_SPLASH_RANGE);
        if (movingobjectposition != nullptr && movingobjectposition->entityHit == living)
        {
            scale = 1.0;
        }
        living->attackEntityFrom(DamageSource::dragonbreath, static_cast<int>(8.0 * scale));
    }

    // The console emits a wide ring of dragon-breath particles on impact and
    // plays the ghast fireball cue. The purple particle proxy is shared with the perched breath attack.
    for (int i = 0; i < 200; ++i)
    {
        double angle = rand->nextDouble() * 3.141592653589793 * 2.0;
        double distance = rand->nextDouble() * DRAGON_FIREBALL_SPLASH_RANGE;
        double dx = std::cos(angle) * distance;
        double dz = std::sin(angle) * distance;
        worldObj->spawnParticle("dragonbreath", posX + dx * 0.1, posY + 0.3, posZ + dz * 0.1, dx, 0.01 + rand->nextDouble() * 0.5, dz);
    }
    worldObj->playSoundEffect(posX + 0.5, posY + 0.5, posZ + 0.5, "random.explode", 1.0f, 0.9f + rand->nextFloat() * 0.1f);
    setEntityDead();
}

} // namespace RevisionEngine
