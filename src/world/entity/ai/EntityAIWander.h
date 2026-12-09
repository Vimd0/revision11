#pragma once

#include "world/entity/ai/EntityAIBase.h"

namespace RevisionEngine::util
{
class Vec3D;
}

namespace RevisionEngine
{

class EntityCreature;

// highest-getBlockPathWeight random spot near the mob (1-in-120 ticks, when
// the mob has not aged past 100) and navigates there at the mob's move speed.
class EntityAIWander : public EntityAIBase
{
public:
    explicit EntityAIWander(EntityCreature* entitycreature);

    bool func_46082_a() override;
    bool func_46084_g() override;
    void func_46080_e() override;

private:
    RevisionEngine::util::Vec3D* func_46096_h();

    EntityCreature* field_46100_a;
    double field_46098_b;
    double field_46099_c;
    double field_46097_d;
};

} // namespace RevisionEngine

