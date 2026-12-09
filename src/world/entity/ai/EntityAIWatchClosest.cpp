#include "world/entity/ai/EntityAIWatchClosest.h"

#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/ai/EntityLookHelper.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityAIWatchClosest::EntityAIWatchClosest(EntityLiving* entityliving, World* world, float f) : field_46105_a(entityliving), field_46103_b(nullptr), field_46104_c(world), field_46101_d(f), field_46102_e(0)
{
    func_46079_a(3);
}

bool EntityAIWatchClosest::func_46082_a()
{
    if (field_46105_a->func_46004_aK()->nextFloat() >= 0.02f)
    {
        return false;
    }
    field_46103_b = field_46104_c->getClosestPlayerToEntity(field_46105_a, field_46101_d);
    return field_46103_b != nullptr;
}

bool EntityAIWatchClosest::func_46084_g()
{
    if (!field_46103_b->isEntityAlive())
    {
        return false;
    }
    if (field_46105_a->getDistanceSqToEntity(field_46103_b) > static_cast<double>(field_46101_d * field_46101_d))
    {
        return false;
    }
    return field_46102_e > 0;
}

void EntityAIWatchClosest::func_46080_e()
{
    field_46102_e = 40 + field_46105_a->func_46004_aK()->nextInt(40);
}

void EntityAIWatchClosest::func_46077_d()
{
    field_46103_b = nullptr;
}

void EntityAIWatchClosest::func_46081_b()
{
    field_46105_a->func_46008_aG()->func_46143_a(field_46103_b->posX, field_46103_b->posY + static_cast<double>(field_46103_b->getEyeHeight()), field_46103_b->posZ, 10.0f, static_cast<float>(field_46105_a->getVerticalFaceSpeed()));
    field_46102_e--;
}

} // namespace RevisionEngine

