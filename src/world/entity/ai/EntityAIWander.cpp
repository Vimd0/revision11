#include "world/entity/ai/EntityAIWander.h"

#include "world/entity/Entity.h"
#include "world/entity/EntityCreature.h"
#include "world/level/pathfinder/INavigate.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

EntityAIWander::EntityAIWander(EntityCreature* entitycreature) : field_46098_b(0.0), field_46099_c(0.0), field_46097_d(0.0), field_46100_a(entitycreature)
{
    func_46079_a(3);
}

bool EntityAIWander::func_46082_a()
{
    if (field_46100_a->func_46011_aM() >= 100)
    {
        return false;
    }
    if (field_46100_a->func_46004_aK()->nextInt(120) != 0)
    {
        return false;
    }
    RevisionEngine::util::Vec3D* vec3d = func_46096_h();
    if (vec3d == nullptr)
    {
        return false;
    }
    field_46098_b = vec3d->xCoord;
    field_46099_c = vec3d->yCoord;
    field_46097_d = vec3d->zCoord;
    return true;
}

bool EntityAIWander::func_46084_g()
{
    return !field_46100_a->func_46012_aJ()->func_46072_b();
}

void EntityAIWander::func_46080_e()
{
    field_46100_a->func_46012_aJ()->func_46071_a(field_46098_b, field_46099_c, field_46097_d, field_46100_a->func_46013_aQ());
}

RevisionEngine::util::Vec3D* EntityAIWander::func_46096_h()
{
    RevisionEngine::util::Random* random = field_46100_a->func_46004_aK();
    bool flag = false;
    int i = -1;
    int j = -1;
    int k = -1;
    float f = -99999.0f;
    for (int l = 0; l < 10; l++)
    {
        int i1 = RevisionEngine::util::MathHelper::floor_double((field_46100_a->posX + static_cast<double>(random->nextInt(13))) - 6.0);
        int j1 = RevisionEngine::util::MathHelper::floor_double((field_46100_a->posY + static_cast<double>(random->nextInt(7))) - 3.0);
        int k1 = RevisionEngine::util::MathHelper::floor_double((field_46100_a->posZ + static_cast<double>(random->nextInt(13))) - 6.0);
        float f1 = field_46100_a->getBlockPathWeight(i1, j1, k1);
        if (f1 > f)
        {
            f = f1;
            i = i1;
            j = j1;
            k = k1;
            flag = true;
        }
    }

    if (flag)
    {
        return RevisionEngine::util::Vec3D::createVector(i, j, k);
    }
    else
    {
        return nullptr;
    }
}

} // namespace RevisionEngine

