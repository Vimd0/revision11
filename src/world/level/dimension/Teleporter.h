#pragma once

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class Entity;
class World;
// Moves entities between dimensions and builds the destination portal.
class Teleporter
{
public:
    Teleporter();

    void placeInPortal(World* world, Entity* entity);
    bool placeInExistingPortal(World* world, Entity* entity);
    bool createPortal(World* world, Entity* entity);

private:
    util::Random* random;
};

} // namespace RevisionEngine