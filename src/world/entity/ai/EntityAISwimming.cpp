#include "world/entity/ai/EntityAISwimming.h"

#include "world/entity/Entity.h"
#include "world/entity/ai/EntityJumpHelper.h"
#include "world/entity/EntityLiving.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityAISwimming::EntityAISwimming(EntityLiving* entityliving) : field_46106_a(entityliving)
{
    func_46079_a(4);
}

bool EntityAISwimming::func_46082_a()
{
    return field_46106_a->func_46004_aK()->nextFloat() < 0.8f && (field_46106_a->isInWater() || field_46106_a->handleLavaMovement());
}

void EntityAISwimming::func_46080_e()
{
    field_46106_a->func_46005_aI()->func_46129_a();
}

} // namespace RevisionEngine

