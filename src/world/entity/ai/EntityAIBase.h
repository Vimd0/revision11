#pragma once

namespace RevisionEngine
{

// Base AI task that can start, continue and reset.
class EntityAIBase
{
public:
    int field_46085_a;

    EntityAIBase() : field_46085_a(0)
    {
    }

    virtual ~EntityAIBase()
    {
    }

    virtual bool func_46082_a() = 0;

    virtual bool func_46084_g()
    {
        return func_46082_a();
    }

    virtual bool func_46078_f()
    {
        return true;
    }

    virtual void func_46080_e()
    {
    }

    virtual void func_46077_d()
    {
    }

    virtual void func_46081_b()
    {
    }

    virtual void func_46079_a(int i)
    {
        field_46085_a = i;
    }

    virtual int func_46083_c()
    {
        return field_46085_a;
    }
};

} // namespace RevisionEngine
