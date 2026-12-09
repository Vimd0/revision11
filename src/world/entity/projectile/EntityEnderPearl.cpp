#include "world/entity/projectile/EntityEnderPearl.h"

#include "world/entity/DamageSource.h"
#include "world/entity/EntityDamageSourceIndirect.h"
#include "world/entity/EntityLiving.h"
#include "util/EnvironmentMode.h"
#include "world/level/World.h"
#include "util/MovingObjectPosition.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MovingObjectType;
using RevisionEngine::util::MovingObjectPosition;

EntityEnderPearl::EntityEnderPearl(World* world) : EntityThrowable(world)
{
    setSize(0.25f, 0.25f);
}

EntityEnderPearl::EntityEnderPearl(World* world, EntityLiving* entityliving) : EntityThrowable(world, entityliving)
{
    setSize(0.25f, 0.25f);
    launch();
}

EntityEnderPearl::EntityEnderPearl(World* world, double d, double d1, double d2) : EntityThrowable(world, d, d1, d2)
{
    setSize(0.25f, 0.25f);
}

const std::string EntityEnderPearl::getEntityString()
{
    return "ThrownEnderpearl";
}

void EntityEnderPearl::onThrowableCollision(MovingObjectPosition* movingobjectposition)
{
    if (movingobjectposition->typeOfHit == MovingObjectType::Entity && movingobjectposition->entityHit != nullptr)
    {
        // Java: DamageSource.causeThrownDamage(this, throwingEntity); the
        // factory is not ported, so build the indirect "thrown" source here.
        movingobjectposition->entityHit->attackEntityFrom((new EntityDamageSourceIndirect("thrown", this, throwingEntity))->setProjectile(), 0);
    }
    for (int i = 0; i < 32; i++)
    {
        worldObj->spawnParticle("portal", posX, posY + rand->nextDouble() * 2.0, posZ, rand->nextGaussian(), 0.0, rand->nextGaussian());
    }
    // Java 1.1 gates only the teleport and the removal on singleplayer; the
    // portal particles above spawn in multiplayer too.
    if (!worldObj->multiplayerWorld)
    {
        if (throwingEntity != nullptr)
        {
            if (!util::EnvironmentMode::isBeta() && !util::EnvironmentMode::isBetaTerrain() && !worldObj->isBetaTerrain())
            {
                worldObj->playSoundEffect(posX, posY, posZ, "mob.endermen.portal", 1.0f, 1.0f); // Not present, but cool to have.
            }
            throwingEntity->teleportToLocation(posX, posY, posZ);
            throwingEntity->fallDistance = 0.0f;
            throwingEntity->attackEntityFrom(DamageSource::fall, 5);
        }
        setEntityDead();
    }
}

std::string EntityEnderPearl::getEntityTexture()
{
    return "";
}

float EntityEnderPearl::getShadowSize()
{
    return 0.0f;
}

} // namespace RevisionEngine
