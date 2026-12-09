#include "world/entity/monster/EntityGiantZombie.h"

#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"

namespace RevisionEngine
{

EntityGiantZombie::EntityGiantZombie(World* world) : EntityMob(world)
{
    entityInit();
    texture = "/mob/zombie.png";
    setSize(3.6f, 10.8f);
    experienceValue = 50;
    moveSpeed = 0.5f;
    attackStrength = 50;
    setEntityHealth(getMaxHealth());
}

const std::string EntityGiantZombie::getEntityString()
{
    return "Giant";
}

void EntityGiantZombie::entityInit()
{
    EntityLiving::entityInit();
}

int EntityGiantZombie::getMaxHealth()
{
    return 100;
}

void EntityGiantZombie::onDeath(DamageSource* damagesource)
{
    // The Beta End Giant is a one-time encounter: remember the kill in the
    // world's saved data so no replacement spawns on a later visit.
    if (worldObj != nullptr && worldObj->getWorldInfo() != nullptr)
    {
        worldObj->getWorldInfo()->setGiantDefeated(true);
    }
    EntityMob::onDeath(damagesource);
}

bool EntityGiantZombie::getCanSpawnHere()
{
    const int i = RevisionEngine::util::MathHelper::floor_double(posX);
    const int j = RevisionEngine::util::MathHelper::floor_double(boundingBox->minY);
    const int k = RevisionEngine::util::MathHelper::floor_double(posZ);
    if (worldObj->getBlockLightValue(i, j, k) < 8)
    {
        return false;
    }
    return EntityLiving::getCanSpawnHere();
}

float EntityGiantZombie::getBlockPathWeight(int i, int j, int k)
{
    return worldObj->getLightBrightness(i, j, k) - 0.5f;
}

} // namespace RevisionEngine

