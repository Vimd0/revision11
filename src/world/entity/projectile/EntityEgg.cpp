#include "world/entity/projectile/EntityEgg.h"

#include "world/entity/EntityDamageSourceIndirect.h"
#include "world/entity/animal/EntityChicken.h"
#include "world/entity/EntityLiving.h"
#include "world/level/World.h"
#include "util/EnvironmentMode.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MovingObjectType;
using RevisionEngine::util::MovingObjectPosition;

EntityEgg::EntityEgg(World* world) : EntityThrowable(world)
{
    setSize(0.25f, 0.25f);
}

EntityEgg::EntityEgg(World* world, EntityLiving* entityliving) : EntityThrowable(world, entityliving)
{
    setSize(0.25f, 0.25f);
    launch();
}

EntityEgg::EntityEgg(World* world, double d, double d1, double d2)
    : EntityThrowable(world, d, d1, d2)
{
    setSize(0.25f, 0.25f);
}

const std::string EntityEgg::getEntityString()
{
    return "ThrownEgg";
}

void EntityEgg::onThrowableCollision(MovingObjectPosition* movingobjectposition)
{
    if (movingobjectposition->typeOfHit == MovingObjectType::Entity)
    {
        if (movingobjectposition->entityHit != nullptr)
        {
            // Java: DamageSource.causeThrownDamage(this, throwingEntity); the
            // factory is not ported, so build the indirect "thrown" source here.
            movingobjectposition->entityHit->attackEntityFrom((new EntityDamageSourceIndirect("thrown", this, throwingEntity))->setProjectile(), 0);
        }
    }
    // A thrown egg that breaks beyond the border must not hatch.
    // Console ignores every spawn attempt that originates outside the map.
    const bool insideMap = worldObj->isWithinWorldBounds(util::MathHelper::floor_double(posX), util::MathHelper::floor_double(posZ));
    if (insideMap && !worldObj->multiplayerWorld && rand->nextInt(8) == 0)
    {
        int i = 1;
        if (rand->nextInt(32) == 0)
        {
            i = 4;
        }
        for (int j = 0; j < i; j++)
        {
            EntityChicken* entitychicken = new EntityChicken(worldObj);
            entitychicken->setDelay(-24000);
            entitychicken->setLocationAndAngles(posX, posY, posZ, rotationYaw, 0.0f);
            worldObj->spawnEntityInWorld(entitychicken);
        }
    }
    // Pocket emits six poof particles, not Java's eight.
    const int poofCount = util::EnvironmentMode::isPocket() ? 6 : 8;
    for (int k = 0; k < poofCount; k++)
    {
        worldObj->spawnParticle("snowballpoof", posX, posY, posZ, 0.0, 0.0, 0.0);
    }
    if (!worldObj->multiplayerWorld)
    {
        setEntityDead();
    }
}

std::string EntityEgg::getEntityTexture()
{
    return "";
}

float EntityEgg::getShadowSize()
{
    return 0.0f;
}

} // namespace RevisionEngine