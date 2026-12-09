#include "world/entity/ai/EntityAITasks.h"

#include "world/entity/ai/EntityAIBase.h"

#include <algorithm>

namespace RevisionEngine
{

// Java's inner-class plumbing but is never dereferenced by EntityAITaskEntry; kept for signature fidelity.
EntityAITasks::EntityAITaskEntry::EntityAITaskEntry(EntityAITasks* parent, int priority, EntityAIBase* action) : field_46114_a(action), field_46112_b(priority)
{
    (void)parent;
}

EntityAITasks::EntityAITasks()
{
}

EntityAITasks::~EntityAITasks()
{
    for (EntityAITaskEntry* entityaitaskentry : field_46120_a)
    {
        delete entityaitaskentry->field_46114_a;
        delete entityaitaskentry;
    }
}

void EntityAITasks::func_46118_a(int i, EntityAIBase* entityaibase)
{
    field_46120_a.push_back(new EntityAITaskEntry(this, i, entityaibase));
}

void EntityAITasks::func_46115_a()
{
    std::vector<EntityAITaskEntry*> arraylist;
    for (EntityAITaskEntry* entityaitaskentry : field_46120_a)
    {
        bool flag = std::find(field_46119_b.begin(), field_46119_b.end(), entityaitaskentry) != field_46119_b.end();
        if (flag)
        {
            if (!entityaitaskentry->field_46114_a->func_46084_g() || !func_46116_a(entityaitaskentry))
            {
                entityaitaskentry->field_46114_a->func_46077_d();
                field_46119_b.erase(std::remove(field_46119_b.begin(), field_46119_b.end(), entityaitaskentry), field_46119_b.end());
            }
        }
        else if (entityaitaskentry->field_46114_a->func_46082_a() && func_46116_a(entityaitaskentry))
        {
            arraylist.push_back(entityaitaskentry);
            field_46119_b.push_back(entityaitaskentry);
        }
    }
    for (EntityAITaskEntry* entityaitaskentry1 : arraylist)
    {
        entityaitaskentry1->field_46114_a->func_46080_e();
    }
    for (EntityAITaskEntry* entityaitaskentry2 : field_46119_b)
    {
        entityaitaskentry2->field_46114_a->func_46081_b();
    }
}

bool EntityAITasks::func_46116_a(EntityAITaskEntry* entityaitaskentry)
{
    for (EntityAITaskEntry* entityaitaskentry1 : field_46120_a)
    {
        if (entityaitaskentry1 == entityaitaskentry)
        {
            continue;
        }
        if (entityaitaskentry->field_46112_b < entityaitaskentry1->field_46112_b)
        {
            continue;
        }
        bool flag = std::find(field_46119_b.begin(), field_46119_b.end(), entityaitaskentry1) != field_46119_b.end();
        if (flag && !func_46117_a(entityaitaskentry, entityaitaskentry1))
        {
            return false;
        }
        if (flag && !entityaitaskentry1->field_46114_a->func_46078_f())
        {
            return false;
        }
    }
    return true;
}

bool EntityAITasks::func_46117_a(EntityAITaskEntry* entityaitaskentry, EntityAITaskEntry* entityaitaskentry1)
{
    return (entityaitaskentry->field_46114_a->func_46083_c() & entityaitaskentry1->field_46114_a->func_46083_c()) == 0;
}

} // namespace RevisionEngine

