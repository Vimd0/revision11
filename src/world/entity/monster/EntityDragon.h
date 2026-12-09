#pragma once

#include "world/entity/monster/EntityDragonBase.h"

#include <vector>

namespace RevisionEngine::util
{
class AxisAlignedBB;
}

namespace RevisionEngine
{

class DragonPart;
class EntityEnderCrystal;
class EntityLiving;

// Ender dragon boss with body parts and a health bar.
class EntityDragon : public EntityDragonBase
{
public:
    explicit EntityDragon(World* world);

    const std::string getEntityString() override;
    std::string getEntityTexture() override;
    void onLivingUpdate() override;
    bool attackEntityFromPart(DragonPart* dragonpart, DamageSource* damagesource, int i) override;
    Entity** getParts() override;
    bool canBeCollidedWith() override;

    double targetX;
    double targetY;
    double targetZ;
    double field_40162_d[64][3];
    int field_40164_e;
    DragonPart* dragonPartArray[9];
    DragonPart* dragonPartHead;
    DragonPart* dragonPartNeck;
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

    enum Action
    {
        HOLDING_PATTERN = 0,
        STRAFE_PLAYER = 1,
        LANDING_APPROACH = 2,
        LANDING = 3,
        TAKEOFF = 4,
        SITTING_FLAMING = 5,
        SITTING_SCANNING = 6,
        SITTING_ATTACKING = 7
    };

    int getAction();
    bool setAction(int action, bool force = false);
    bool isVulnerable();
    void handleCrystalDestroyed(DamageSource* source);
    int remainingCrystalsCount;

    void func_40160_a(int i, float f, double out[3]);
    int func_41010_ax();

protected:
    void entityInit() override;
    void onDeathUpdate() override;
    void despawnEntity() override;
    std::string getHurtSound() override;

private:
    Entity* target;
    Entity* attackTarget;

    void updateDragonAction();
    void spawnBreathParticles();
    void damageBreathTargets();
    int getPodiumY() const;
    int getPerchY() const;

    int actionTicks;
    int fireballCharge;
    int sittingDamageReceived;
    int flameAttacks;
    bool holdingPatternClockwise;
    int growlTimer;
    double holdingPatternAngle;
    float previousFlapCos;

    struct DragonNode
    {
        double x;
        double y;
        double z;
    };

    std::vector<DragonNode> nodes;
    int nodeAdjacency[24];
    std::vector<int> currentPath;
    std::size_t pathCursor;
    bool pathHasFinal;
    double pathFinalX;
    double pathFinalY;
    double pathFinalZ;

    void initNodes();
    int findClosestNode(double x, double y, double z);
    int findClosestNode();
    std::vector<int> findPath(int startIndex, int endIndex);
    void navigateToNextPathNode();
    void strafeAttackTarget();
    void updatePerchRotation();
    double getHeadYOffset();
    void getHeadPosition(double out[3]);
    void fireDragonFireball();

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
