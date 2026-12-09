#pragma once

#include "world/entity/ai/EntityAIBase.h"

namespace RevisionEngine
{

class EntityLiving;
class EntityMob;
class World;

// Chases the mob's last attacker (or the nearest vulnerable player within
// range) and lands attackEntityAsMob on a 20-tick cooldown once the mob is
// within 2 blocks; updates every tick from func_46081_b().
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

