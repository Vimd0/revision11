#include "world/entity/ai/EntityAIAttackOnCollide.h"

#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/ai/EntityLookHelper.h"
#include "world/entity/EntityMob.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/pathfinder/INavigate.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"

#include <algorithm>

namespace RevisionEngine
{

EntityAIAttackOnCollide::EntityAIAttackOnCollide(EntityMob* entitymob, World* world, float f) : field_46095_a(world), field_46093_b(entitymob), field_46094_c(nullptr), field_46091_d(0), field_46092_e(f)
{
    func_46079_a(3);
}

bool EntityAIAttackOnCollide::func_46082_a()
{
    field_46094_c = func_46090_h();
    return field_46094_c != nullptr;
}

void EntityAIAttackOnCollide::func_46081_b()
{
    field_46093_b->func_46012_aJ()->func_46070_a(field_46094_c, field_46093_b->func_46013_aQ());
    field_46093_b->func_46008_aG()->func_46141_a(field_46094_c, 30.0f, 30.0f);
    field_46091_d = std::max(field_46091_d - 1, 0);
    double d = 4.0;
    if (field_46093_b->getDistanceSqToEntity(field_46094_c) > d)
    {
        return;
    }
    if (field_46091_d > 0)
    {
        return;
    }
    field_46091_d = 20;
    field_46093_b->attackEntityAsMob(field_46094_c);
}

EntityLiving* EntityAIAttackOnCollide::func_46090_h()
{
    EntityLiving* obj = field_46093_b->func_46007_aL();
    if (obj == nullptr)
    {
        obj = field_46095_a->getClosestVulnerablePlayerToEntity(field_46093_b, field_46092_e);
    }
    if (obj == nullptr)
    {
        return nullptr;
    }
    if (obj->boundingBox->maxY <= field_46093_b->boundingBox->minY || obj->boundingBox->minY >= field_46093_b->boundingBox->maxY)
    {
        return nullptr;
    }
    if (!field_46093_b->canEntityBeSeen(obj))
    {
        return nullptr;
    }
    return obj;
}

} // namespace RevisionEngine

