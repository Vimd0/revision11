#include "world/entity/ai/EntityAILookIdle.h"

#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/ai/EntityLookHelper.h"
#include "util/Random.h"

#include <cmath>

namespace RevisionEngine
{

EntityAILookIdle::EntityAILookIdle(EntityLiving* entityliving) : field_46087_b(0.0), field_46088_c(0.0), field_46086_d(0), field_46089_a(entityliving)
{
    func_46079_a(3);
}

bool EntityAILookIdle::func_46082_a()
{
    return field_46089_a->func_46004_aK()->nextFloat() < 0.02f;
}

bool EntityAILookIdle::func_46084_g()
{
    return field_46086_d >= 0;
}

void EntityAILookIdle::func_46080_e()
{
    double d = 6.283185307179586 * field_46089_a->func_46004_aK()->nextFloat();
    field_46087_b = std::cos(d);
    field_46088_c = std::sin(d);
    field_46086_d = 20 + field_46089_a->func_46004_aK()->nextInt(20);
}

void EntityAILookIdle::func_46081_b()
{
    field_46086_d--;
    field_46089_a->func_46008_aG()->func_46143_a(field_46089_a->posX + field_46087_b, field_46089_a->posY + static_cast<double>(field_46089_a->getEyeHeight()), field_46089_a->posZ + field_46088_c, 10.0f, static_cast<float>(field_46089_a->getVerticalFaceSpeed()));
}

} // namespace RevisionEngine

