#pragma once

#include <vector>

namespace RevisionEngine
{

class EntityAIBase;

// Ordered task list ticked by EntityLiving: addTask() appends by insertion order
// and the executor skips tasks that conflict with a running task's priority or mask.
class EntityAITasks
{
public:
    class EntityAITaskEntry
{
    public:
        EntityAITaskEntry(EntityAITasks* parent, int priority, EntityAIBase* action);

        EntityAIBase* field_46114_a;
        int field_46112_b;
    };

    EntityAITasks();
    ~EntityAITasks();
    void func_46115_a();

private:
    bool func_46116_a(EntityAITaskEntry* entityaitaskentry);
    bool func_46117_a(EntityAITaskEntry* entityaitaskentry, EntityAITaskEntry* entityaitaskentry1);

    std::vector<EntityAITaskEntry*> field_46120_a;
    std::vector<EntityAITaskEntry*> field_46119_b;
};

} // namespace RevisionEngine

