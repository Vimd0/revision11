#pragma once

namespace RevisionEngine
{

class Entity;
class WorldRenderer;

class EntitySorter
{
public:
    explicit EntitySorter(Entity* entity);

    int sortByDistanceToEntity(WorldRenderer* worldrenderer, WorldRenderer* worldrenderer1);

private:
    double entityPosX;
    double entityPosY;
    double entityPosZ;
};

} // namespace RevisionEngine
