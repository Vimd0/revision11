#include "client/particle/EntityCrit2FX.h"

#include "world/entity/Entity.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityCrit2FX::EntityCrit2FX(World* world, Entity* entity) : EntityCrit2FX(world, entity, "crit")
{
}

EntityCrit2FX::EntityCrit2FX(World* world, Entity* entity, const std::string& s) : EntityFX(world, entity->posX, entity->boundingBox->minY + static_cast<double>(entity->height / 2.0f), entity->posZ, entity->motionX, entity->motionY, entity->motionZ)
{
    field_35133_ay = 0;
    field_35132_az = 0;
    field_35134_a = entity;
    field_35132_az = 3;
    field_40105_ay = s;
    onUpdate();
}

void EntityCrit2FX::renderParticle(Tessellator*, float, float, float, float, float, float)
{
}

void EntityCrit2FX::onUpdate()
{
    for (int i = 0; i < 16; i++)
    {
        double d = rand->nextFloat() * 2.0f - 1.0f;
        double d1 = rand->nextFloat() * 2.0f - 1.0f;
        double d2 = rand->nextFloat() * 2.0f - 1.0f;
        if (d * d + d1 * d1 + d2 * d2 <= 1.0)
        {
            double d3 = field_35134_a->posX + (d * static_cast<double>(field_35134_a->width)) / 4.0;
            double d4 = field_35134_a->boundingBox->minY + static_cast<double>(field_35134_a->height / 2.0f) + (d1 * static_cast<double>(field_35134_a->height)) / 4.0;
            double d5 = field_35134_a->posZ + (d2 * static_cast<double>(field_35134_a->width)) / 4.0;
            worldObj->spawnParticle(field_40105_ay, d3, d4, d5, d, d1 + 0.20000000000000001, d2);
        }
    }
    field_35133_ay++;
    if (field_35133_ay >= field_35132_az)
    {
        setEntityDead();
    }
}

int EntityCrit2FX::getFXLayer()
{
    return 3;
}

} // namespace RevisionEngine
