#include "world/entity/projectile/EntitySnowball.h"

#include "world/entity/monster/EntityBlaze.h"
#include "world/entity/EntityDamageSourceIndirect.h"
#include "world/entity/EntityLiving.h"
#include "world/level/World.h"
#include "util/EnvironmentMode.h"
#include "util/MovingObjectPosition.h"

namespace RevisionEngine
{

using RevisionEngine::util::MovingObjectType;
using RevisionEngine::util::MovingObjectPosition;

EntitySnowball::EntitySnowball(World* world) : EntityThrowable(world)
{
    setSize(0.25f, 0.25f);
}

EntitySnowball::EntitySnowball(World* world, EntityLiving* entityliving) : EntityThrowable(world, entityliving)
{
    setSize(0.25f, 0.25f);
    launch();
}

EntitySnowball::EntitySnowball(World* world, double d, double d1, double d2) : EntityThrowable(world, d, d1, d2)
{
    setSize(0.25f, 0.25f);
}

const std::string EntitySnowball::getEntityString()
{
    return "Snowball";
}

void EntitySnowball::onThrowableCollision(MovingObjectPosition* movingobjectposition)
{
    if (movingobjectposition->typeOfHit == MovingObjectType::Entity && movingobjectposition->entityHit != nullptr)
    {
        int incomingDamage = 0;
        if (dynamic_cast<EntityBlaze*>(movingobjectposition->entityHit) != nullptr)
        {
            incomingDamage = 3;
        }
        // Java: DamageSource.causeThrownDamage(this, throwingEntity); the
        // factory is not ported, so build the indirect "thrown" source here.
        movingobjectposition->entityHit->attackEntityFrom((new EntityDamageSourceIndirect("thrown", this, throwingEntity))->setProjectile(), incomingDamage);
    }
    // Pocket emits six poof particles, not Java's eight.
    const int poofCount = util::EnvironmentMode::isPocket() ? 6 : 8;
    for (int i = 0; i < poofCount; i++)
    {
        worldObj->spawnParticle("snowballpoof", posX, posY, posZ, 0.0, 0.0, 0.0);
    }
    if (!worldObj->multiplayerWorld)
    {
        setEntityDead();
    }
}

std::string EntitySnowball::getEntityTexture()
{
    return "";
}

float EntitySnowball::getShadowSize()
{
    return 0.0f;
}

} // namespace RevisionEngine