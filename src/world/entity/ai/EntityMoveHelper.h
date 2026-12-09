#pragma once

namespace RevisionEngine
{

class EntityLiving;

// EntityLiving toward a target position each tick from func_46034_a(): turns
// the yaw toward the target (max 30 degrees/tick), sets moveForward to the
// configured speed, and requests a jump when the target is above the mob.
class EntityMoveHelper
{
public:
    EntityMoveHelper(EntityLiving* entityliving, float f);

    void func_46035_a(double d, double d1, double d2);
    void func_46033_a(float f);
    void func_46034_a();

private:
    EntityLiving* field_46041_a;
    double field_46039_b;
    double field_46040_c;
    double field_46037_d;
    float field_46038_e;
    bool field_46036_f;
};

} // namespace RevisionEngine

