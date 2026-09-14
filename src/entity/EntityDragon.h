#pragma once

#include "entity/EntityDragonBase.h"

namespace RevisionEngine::util
{
class AxisAlignedBB;
}

namespace RevisionEngine
{

class DragonPart;
class EntityEnderCrystal;
class EntityLiving;
class EntityDragon : public EntityDragonBase
{
public:
    explicit EntityDragon(World* world);

    const std::string getEntityString() override;
    void onLivingUpdate() override;
    bool attackEntityFromPart(DragonPart* dragonpart, DamageSource* damagesource, int i) override;
    Entity** getParts() override;
    bool canBeCollidedWith() override;

    double targetX;
    double targetY;
    double targetZ;
    double field_40162_d[64][3];
    int field_40164_e;
    DragonPart* dragonPartArray[8];
    DragonPart* dragonPartHead;
    DragonPart* dragonPartBody;
    DragonPart* field_40170_ar;
    DragonPart* field_40169_as;
    DragonPart* field_40168_at;
    DragonPart* field_40175_au;
    DragonPart* field_40174_av;
    float field_40173_aw;
    float field_40172_ax;
    bool field_40163_ay;
    bool field_40161_az;
    int field_40178_aA;
    EntityEnderCrystal* healingEnderCrystal;

    void func_40160_a(int i, float f, double out[3]);
    int func_41010_ax();

protected:
    void entityInit() override;
    void onDeathUpdate() override;
    void despawnEntity() override;

private:
    Entity* target;

    void func_41011_ay();
    void func_41007_az();
    void func_41008_a(std::vector<Entity*>& list);
    void func_41009_b(std::vector<Entity*>& list);
    void func_41006_aA();
    float func_40159_b(double d);
    bool func_40158_a(RevisionEngine::util::AxisAlignedBB* axisalignedbb);
    void func_41012_a(int i, int j);
};

} // namespace RevisionEngine
