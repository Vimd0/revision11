#include "world/entity/projectile/EntityExpBottle.h"

#include "world/entity/EntityXPOrb.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "util/Random.h"
#include "world/level/World.h"

namespace RevisionEngine
{

using RevisionEngine::util::MovingObjectPosition;

EntityExpBottle::EntityExpBottle(World* world) : EntityThrowable(world)
{
    setSize(0.25f, 0.25f);
}

EntityExpBottle::EntityExpBottle(World* world, EntityLiving* entityliving) : EntityThrowable(world, entityliving)
{
    setSize(0.25f, 0.25f);
    launch();
}

EntityExpBottle::EntityExpBottle(World* world, double d, double d1, double d2) : EntityThrowable(world, d, d1, d2)
{
    setSize(0.25f, 0.25f);
}

float EntityExpBottle::func_40077_c()
{
    // Console quirk: Throwable's constructor calls the throw power/angle hooks
    // before the subclass exists, so the base values 1.5 / 0 are used.
    return 1.5f;
}

float EntityExpBottle::func_40074_d()
{
    return 0.0f;
}

float EntityExpBottle::func_40075_e()
{
    return 0.07f;
}

void EntityExpBottle::onThrowableCollision(MovingObjectPosition*)
{
    if (!worldObj->multiplayerWorld)
    {
        worldObj->playAuxSFX(2002, RevisionEngine::util::MathHelper::floor_double(posX + 0.5), RevisionEngine::util::MathHelper::floor_double(posY + 0.5), RevisionEngine::util::MathHelper::floor_double(posZ + 0.5), 0);
        int i = 3 + worldObj->rand->nextInt(5) + worldObj->rand->nextInt(5);
        while (i > 0)
        {
            int j = EntityXPOrb::getXPSplit(i);
            i -= j;
            worldObj->spawnEntityInWorld(new EntityXPOrb(worldObj, posX, posY, posZ, j));
        }
        setEntityDead();
    }
}

} // namespace RevisionEngine
