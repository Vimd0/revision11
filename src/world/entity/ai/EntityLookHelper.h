#pragma once

namespace RevisionEngine
{

class Entity;
class EntityLiving;

// EntityLiving's pitch/yaw toward a target position at a bounded rate each
// tick from func_46142_a(); mobs point at the player via the watch/idle tasks.
class EntityLookHelper
{
public:
    explicit EntityLookHelper(EntityLiving* entityliving);

    void func_46141_a(Entity* entity, float f, float f1);
    void func_46143_a(double d, double d1, double d2, float f, float f1);
    void func_46142_a();

private:
    float func_46144_a(float f, float f1, float f2);

    EntityLiving* field_46151_a;
    float field_46149_b;
    float field_46150_c;
    bool field_46147_d;
    double field_46148_e;
    double field_46145_f;
    double field_46146_g;
};

} // namespace RevisionEngine

