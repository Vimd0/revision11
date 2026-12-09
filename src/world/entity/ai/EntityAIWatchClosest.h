#pragma once

#include "world/entity/ai/EntityAIBase.h"

namespace RevisionEngine
{

class EntityLiving;
class World;

// Occasionally locks onto the nearest player within range and turns the mob's
// look helper toward the player's eye position for 40-80 ticks.
class EntityAIWatchClosest : public EntityAIBase
{
public:
    EntityAIWatchClosest(EntityLiving* entityliving, World* world, float f);

    bool func_46082_a() override;
    bool func_46084_g() override;
    void func_46080_e() override;
    void func_46077_d() override;
    void func_46081_b() override;

private:
    EntityLiving* field_46105_a;
    EntityLiving* field_46103_b;
    World* field_46104_c;
    float field_46101_d;
    int field_46102_e;
};

} // namespace RevisionEngine

