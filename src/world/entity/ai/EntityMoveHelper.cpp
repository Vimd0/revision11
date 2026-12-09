#include "world/entity/ai/EntityMoveHelper.h"

#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"

#include <cmath>

namespace RevisionEngine
{

EntityMoveHelper::EntityMoveHelper(EntityLiving* entityliving, float f) : field_46036_f(false), field_46041_a(entityliving), field_46039_b(entityliving->posX), field_46040_c(entityliving->posY), field_46037_d(entityliving->posZ), field_46038_e(f)
{
}

void EntityMoveHelper::func_46035_a(double d, double d1, double d2)
{
    field_46039_b = d;
    field_46040_c = d1;
    field_46037_d = d2;
    field_46036_f = true;
}

void EntityMoveHelper::func_46033_a(float f)
{
    field_46038_e = f;
}

void EntityMoveHelper::func_46034_a()
{
    field_46041_a->func_46010_f(0.0f);
    if (!field_46036_f)
    {
        return;
    }
    field_46036_f = false;
    int i = RevisionEngine::util::MathHelper::floor_double(field_46041_a->boundingBox->minY + 0.5);
    double d = field_46039_b - field_46041_a->posX;
    double d1 = field_46037_d - field_46041_a->posZ;
    double d2 = field_46040_c - static_cast<double>(i);
    float f = static_cast<float>((std::atan2(d1, d) * 180.0) / 3.1415927410125732) - 90.0f;
    float f1;
    for (f1 = f - field_46041_a->rotationYaw; f1 < -180.0f; f1 += 360.0f)
    {
    }
    for (; f1 >= 180.0f; f1 -= 360.0f)
    {
    }
    if (f1 > 30.0f)
    {
        f1 = 30.0f;
    }
    if (f1 < -30.0f)
    {
        f1 = -30.0f;
    }
    field_46041_a->rotationYaw += f1;
    field_46041_a->func_46010_f(field_46038_e);
    field_46041_a->func_46003_g(d2 > 0.0);
}

} // namespace RevisionEngine

