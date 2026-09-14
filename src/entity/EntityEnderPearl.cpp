#include "entity/EntityEnderPearl.h"

#include "entity/DamageSource.h"
#include "entity/EntityLiving.h"
#include "world/World.h"
#include "util/MovingObjectPosition.h"
#include "util/Random.h"

namespace RevisionEngine
{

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

const std::string EntityEnderPearl::getEntityString()
{
    return "ThrownEnderpearl";
}

void EntityEnderPearl::onThrowableCollision(MovingObjectPosition* movingobjectposition)
{
    (void)movingobjectposition;
    if (worldObj->multiplayerWorld)
    {
        return;
    }
    for (int i = 0; i < 32; i++)
    {
        worldObj->spawnParticle("portal", posX, posY + rand->nextDouble() * 2.0, posZ, rand->nextGaussian(), 0.0, rand->nextGaussian());
    }
    if (throwingEntity != nullptr)
    {
        throwingEntity->teleportToLocation(posX, posY, posZ);
        throwingEntity->fallDistance = 0.0f;
        throwingEntity->attackEntityFrom(DamageSource::fall, 5);
    }
    setEntityDead();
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
