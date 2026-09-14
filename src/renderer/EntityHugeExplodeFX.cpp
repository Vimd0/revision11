#include "renderer/EntityHugeExplodeFX.h"

#include "renderer/Tessellator.h"
#include "world/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityHugeExplodeFX::EntityHugeExplodeFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    field_35139_a = 0;
    field_35138_ay = 0;
    field_35138_ay = 8;
}

void EntityHugeExplodeFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
}

void EntityHugeExplodeFX::onUpdate()
{
    for (int i = 0; i < 6; i++)
    {
        double d = posX + (rand->nextDouble() - rand->nextDouble()) * 4.0;
        double d1 = posY + (rand->nextDouble() - rand->nextDouble()) * 4.0;
        double d2 = posZ + (rand->nextDouble() - rand->nextDouble()) * 4.0;
        worldObj->spawnParticle("largeexplode", d, d1, d2, static_cast<float>(field_35139_a) / static_cast<float>(field_35138_ay), 0.0, 0.0);
    }
    field_35139_a++;
    if (field_35139_a == field_35138_ay)
    {
        setEntityDead();
    }
}

int EntityHugeExplodeFX::getFXLayer()
{
    return 1;
}

} // namespace RevisionEngine
