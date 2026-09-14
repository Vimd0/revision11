#pragma once

namespace RevisionEngine
{

class EntityLiving;

// One jump request per tick: mobs call func_46129_a() and func_46130_b()
// (ticked from func_46014_aS) turns it into EntityLiving::func_46003_g(true).
class EntityJumpHelper
{
public:
    explicit EntityJumpHelper(EntityLiving* entityliving);

    void func_46129_a();
    void func_46130_b();

private:
    EntityLiving* field_46132_a;
    bool field_46131_b;
};

} // namespace RevisionEngine

