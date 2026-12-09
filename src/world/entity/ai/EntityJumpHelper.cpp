#include "world/entity/ai/EntityJumpHelper.h"

#include "world/entity/EntityLiving.h"

namespace RevisionEngine
{

EntityJumpHelper::EntityJumpHelper(EntityLiving* entityliving) : field_46131_b(false), field_46132_a(entityliving)
{
}

void EntityJumpHelper::func_46129_a()
{
    field_46131_b = true;
}

void EntityJumpHelper::func_46130_b()
{
    if (!field_46131_b)
    {
        return;
    }
    field_46132_a->func_46003_g(true);
    field_46131_b = false;
}

} // namespace RevisionEngine

