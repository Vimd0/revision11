#include "world/level/pathfinder/PathNavigate.h"

#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/ai/EntityMoveHelper.h"
#include "world/level/pathfinder/PathEntity.h"
#include "world/level/World.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

PathNavigate::PathNavigate(EntityLiving* entityliving, World* world) : field_46075_c(nullptr), field_46073_d(0.0f), field_46076_a(entityliving), field_46074_b(world)
{
}

void PathNavigate::func_46071_a(double d, double d1, double d2, float f)
{
    field_46075_c = field_46074_b->getEntityPathToXYZ(field_46076_a, static_cast<int>(d), static_cast<int>(d1), static_cast<int>(d2), 10.0f);
    field_46073_d = f;
}

void PathNavigate::func_46070_a(EntityLiving* entityliving, float f)
{
    field_46075_c = field_46074_b->getPathToEntity(field_46076_a, entityliving, 16.0f);
    field_46073_d = f;
}

void PathNavigate::func_46069_a()
{
    if (field_46075_c == nullptr)
    {
        return;
    }
    float f = field_46076_a->width;
    RevisionEngine::util::Vec3D* vec3d;
    for (vec3d = field_46075_c->getPosition(field_46076_a); vec3d != nullptr && vec3d->squareDistanceTo(field_46076_a->posX, vec3d->yCoord, field_46076_a->posZ) < static_cast<double>(f * f);)
    {
        field_46075_c->incrementPathIndex();
        if (field_46075_c->isFinished())
        {
            vec3d = nullptr;
            field_46075_c = nullptr;
        }
        else
        {
            vec3d = field_46075_c->getPosition(field_46076_a);
        }
    }

    if (vec3d == nullptr)
    {
        return;
    }
    field_46076_a->func_46009_aH()->func_46033_a(field_46073_d);
    field_46076_a->func_46009_aH()->func_46035_a(vec3d->xCoord, vec3d->yCoord, vec3d->zCoord);
}

bool PathNavigate::func_46072_b()
{
    return field_46075_c == nullptr || field_46075_c->isFinished();
}

} // namespace RevisionEngine

