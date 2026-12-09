#pragma once

#include "world/entity/ai/EntityAIBase.h"

namespace RevisionEngine
{

class EntityLiving;

// idle head-turn: 1-in-50 ticks the mob faces a random horizontal direction
// for 20-40 ticks.
class EntityAILookIdle : public EntityAIBase
{
public:
    explicit EntityAILookIdle(EntityLiving* entityliving);

    bool func_46082_a() override;
    bool func_46084_g() override;
    void func_46080_e() override;
    void func_46081_b() override;

private:
    EntityLiving* field_46089_a;
    double field_46087_b;
    double field_46088_c;
    int field_46086_d;
};

} // namespace RevisionEngine

