#include "client/renderer/RenderSorter.h"

#include "world/entity/EntityLiving.h"
#include "client/renderer/WorldRenderer.h"

namespace RevisionEngine
{

RenderSorter::RenderSorter(EntityLiving* entityliving) : baseEntity(entityliving)
{
}

int RenderSorter::doCompare(WorldRenderer* worldrenderer, WorldRenderer* worldrenderer1)
{
    bool flag = worldrenderer->isInFrustum;
    bool flag1 = worldrenderer1->isInFrustum;
    if (flag && !flag1)
    {
        return 1;
    }
    if (flag1 && !flag)
    {
        return -1;
    }
    double d = worldrenderer->distanceToEntitySquared(baseEntity);
    double d1 = worldrenderer1->distanceToEntitySquared(baseEntity);
    if (d < d1)
    {
        return 1;
    }
    if (d > d1)
    {
        return -1;
    }
    else
    {
        return worldrenderer->chunkIndex >= worldrenderer1->chunkIndex ? -1 : 1;
    }
}

} // namespace RevisionEngine
