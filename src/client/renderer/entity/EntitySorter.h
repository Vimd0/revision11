#pragma once

namespace RevisionEngine
{

class Entity;
class WorldRenderer;

// Orders world renderers by distance from a fixed entity position.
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
