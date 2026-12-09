#pragma once

#include <array>
#include <string>
#include <vector>

#include "util/Random.h"

namespace RevisionEngine
{

class Entity;
class EntityFX;
class RenderEngine;
class Tessellator;
class World;

// Owns and draws the world particle layers, and creates block break and hit effects.
class EffectRenderer
{
public:
    EffectRenderer(World* world, RenderEngine* renderengine);
    ~EffectRenderer();

    void addEffect(EntityFX* entityfx);
    void updateEffects();
    void renderParticles(Entity* entity, float f);
    void func_1187_b(Entity* entity, float f);
    void clearEffects(World* world);
    void addBlockDestroyEffects(int i, int j, int k, int l, int i1);
    void addBlockHitEffects(int i, int j, int k, int l);
    std::string getStatistics();

private:
    World* worldObj;
    std::array<std::vector<EntityFX*>, 4> fxLayers;
    RenderEngine* renderer;
    util::Random* rand;
};

} // namespace RevisionEngine

