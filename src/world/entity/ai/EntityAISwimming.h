#pragma once

#include "world/entity/ai/EntityAIBase.h"

namespace RevisionEngine
{

class EntityLiving;

// water/lava rise and thrash: shouldExecute is a random gate, startExecuting latches a jump.
class EntityAISwimming : public EntityAIBase
{
public:
    explicit EntityAISwimming(EntityLiving* entityliving);

    bool func_46082_a() override;
    void func_46080_e() override;

private:
    EntityLiving* field_46106_a;
};

} // namespace RevisionEngine

