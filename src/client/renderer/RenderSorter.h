#pragma once

namespace RevisionEngine
{

class EntityLiving;
class WorldRenderer;

// Orders world renderers by distance from the camera entity.
class RenderSorter
{
public:
    explicit RenderSorter(EntityLiving* entityliving);

    int doCompare(WorldRenderer* worldrenderer, WorldRenderer* worldrenderer1);

private:
    EntityLiving* baseEntity;
};

} // namespace RevisionEngine
