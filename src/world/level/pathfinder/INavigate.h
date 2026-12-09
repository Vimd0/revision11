#pragma once

namespace RevisionEngine
{

class EntityLiving;

// Interface for entity path navigation.
class INavigate
{
public:
    virtual ~INavigate() = default;

    virtual void func_46071_a(double d, double d1, double d2, float f) = 0;
    virtual void func_46070_a(EntityLiving* entityliving, float f) = 0;
    virtual void func_46069_a() = 0;
    virtual bool func_46072_b() = 0;
};

} // namespace RevisionEngine

