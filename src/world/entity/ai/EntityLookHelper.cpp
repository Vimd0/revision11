#include "world/entity/ai/EntityLookHelper.h"

#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"

#include <cmath>

namespace RevisionEngine
{

EntityLookHelper::EntityLookHelper(EntityLiving* entityliving) : field_46149_b(0.0f), field_46147_d(false), field_46148_e(0.0), field_46145_f(0.0), field_46146_g(0.0), field_46151_a(entityliving)
{
}

void EntityLookHelper::func_46141_a(Entity* entity, float f, float f1)
{
    field_46148_e = entity->posX;
    if (dynamic_cast<EntityLiving*>(entity) != nullptr)
    {
        field_46145_f = entity->posY + static_cast<double>(static_cast<EntityLiving*>(entity)->getEyeHeight());
    }
    else
    {
        field_46145_f = (entity->boundingBox->minY + entity->boundingBox->maxY) / 2.0;
    }
    field_46146_g = entity->posZ;
    field_46149_b = f;
    field_46150_c = f1;
    field_46147_d = true;
}

void EntityLookHelper::func_46143_a(double d, double d1, double d2, float f, float f1)
{
    field_46148_e = d;
    field_46145_f = d1;
    field_46146_g = d2;
    field_46149_b = f;
    field_46150_c = f1;
    field_46147_d = true;
}

void EntityLookHelper::func_46142_a()
{
    field_46151_a->rotationPitch = 0.0f;
    if (!field_46147_d)
    {
        return;
    }
    field_46147_d = false;
    double d = field_46148_e - field_46151_a->posX;
    double d1 = field_46145_f - (field_46151_a->posY + static_cast<double>(field_46151_a->getEyeHeight()));
    double d2 = field_46146_g - field_46151_a->posZ;
    double d3 = RevisionEngine::util::MathHelper::sqrt_double(d * d + d2 * d2);
    float f = static_cast<float>((std::atan2(d2, d) * 180.0) / 3.1415927410125732) - 90.0f;
    float f1 = static_cast<float>(-((std::atan2(d1, d3) * 180.0) / 3.1415927410125732));
    field_46151_a->rotationPitch = func_46144_a(field_46151_a->rotationPitch, f1, field_46150_c);
    field_46151_a->rotationYaw = func_46144_a(field_46151_a->rotationYaw, f, field_46149_b);
}

float EntityLookHelper::func_46144_a(float f, float f1, float f2)
{
    float f3;
    for (f3 = f1 - f; f3 < -180.0f; f3 += 360.0f)
    {
    }
    for (; f3 >= 180.0f; f3 -= 360.0f)
    {
    }
    if (f3 > f2)
    {
        f3 = f2;
    }
    if (f3 < -f2)
    {
        f3 = -f2;
    }
    return f + f3;
}

} // namespace RevisionEngine

