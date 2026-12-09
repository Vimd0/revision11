#pragma once

namespace RevisionEngine
{

class EntityLiving;
class WorldRenderer;

class RenderSorter
{
public:
    explicit RenderSorter(EntityLiving* entityliving);

    int doCompare(WorldRenderer* worldrenderer, WorldRenderer* worldrenderer1);

private:
    EntityLiving* baseEntity;
};

} // namespace RevisionEngine
