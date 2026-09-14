#include "entity/EntityGiantZombie.h"

#include "world/World.h"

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

float EntityGiantZombie::getBlockPathWeight(int i, int j, int k)
{
    return worldObj->getLightBrightness(i, j, k) - 0.5f;
}

} // namespace RevisionEngine

