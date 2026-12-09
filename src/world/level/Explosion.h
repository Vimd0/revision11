#pragma once

#include "world/level/chunk/ChunkPosition.h"

#include <unordered_set>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class Entity;
class World;

// Applies block damage and knockback around an explosion.
class Explosion
{
public:
    bool isFlaming;

private:
    RevisionEngine::util::Random* const explosionRNG;
    World* worldObj;

public:
    double explosionX;
    double explosionY;
    double explosionZ;
    Entity* exploder;
    float explosionSize;
    std::unordered_set<ChunkPosition> destroyedBlockPositions;

public:
    Explosion(World* world, Entity* entity, double d, double d1, double d2, float f);
    ~Explosion();

    void doExplosionA();
    void doExplosionB(bool flag);
};

} // namespace RevisionEngine
