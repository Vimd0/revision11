#pragma once

#include "world/entity/ai/EntityAIBase.h"

namespace RevisionEngine
{

class EntityLiving;
class EntityMob;
class World;

// Chases the last attacker or the nearest vulnerable player within range and
// attacks on a 20-tick cooldown within 2 blocks; updates each tick.
class EntityAIAttackOnCollide : public EntityAIBase
{
public:
    EntityAIAttackOnCollide(EntityMob* entitymob, World* world, float f);

    bool func_46082_a() override;
    void func_46081_b() override;

private:
    EntityLiving* func_46090_h();

    World* field_46095_a;
    EntityMob* field_46093_b;
    EntityLiving* field_46094_c;
    int field_46091_d;
    float field_46092_e;
};

} // namespace RevisionEngine

