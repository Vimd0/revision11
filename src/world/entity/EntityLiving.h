#pragma once

#include "world/entity/EnumCreatureAttribute.h"
#include "world/entity/Entity.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
class NBTTagList;
}

namespace RevisionEngine::util
{
class MovingObjectPosition;
}

namespace RevisionEngine
{

class CombatTracker;
class Entity;
class EntityAITasks;
class EntityJumpHelper;
class EntityLookHelper;
class EntityMoveHelper;
class INavigate;
class ItemStack;
class Potion;
class PotionEffect;

// The "/mob/char.png" texture default and entityType (empty string for Java's
// null, never read here) follow the Java field values. getMaxHealth() stays
// pure virtual (Java abstract), so EntityLiving is not instantiable directly.
// entityInit() is not called from this constructor (the base Entity never calls
// the pure virtual); concrete subclasses call it first.
class EntityLiving : public Entity
{
public:
    explicit EntityLiving(World* world);
    ~EntityLiving() override;

    int heartsHalvesLife;
    float field_9365_p;
    float field_9363_r;
    float renderYawOffset;
    float prevRenderYawOffset;
    float field_46015_bf;
    float field_46016_bg;
    float field_9362_u;
    float field_9361_v;
    float field_9360_w;
    float field_9359_x;
    bool field_9358_y;
    std::string texture;
    bool field_9355_A;
    float field_9353_B;
    std::string entityType;
    float field_9349_D;
    int scoreValue;
    float field_9345_F;
    float landMovementFactor;
    float jumpMovementFactor;
    float prevSwingProgress;
    float swingProgress;
    bool swinging;
    int swingTime;
    int prevHealth;
    int hurtTime;
    int maxHurtTime;
    int hurtResistantTime;
    int hurtResistantTimePrev;
    float attackedAtYaw;
    int deathTime;
    int attackTime;
    float prevCameraPitch;
    float cameraPitch;
    int field_9326_T;
    float field_9325_U;
    float field_705_Q;
    float field_704_R;
    float field_703_S;
    int arrowHitTempCounter;
    int arrowHitTimer;
    float field_9348_ae;

    RevisionEngine::util::Random* func_46004_aK();
    EntityLiving* func_46007_aL();
    int func_46011_aM();
    EntityLookHelper* func_46008_aG();
    EntityMoveHelper* func_46009_aH();
    EntityJumpHelper* func_46005_aI();
    INavigate* func_46012_aJ();

    bool canEntityBeSeen(Entity* entity);
    std::string getEntityTexture() override;
    bool canBeCollidedWith() override;
    bool canBePushed() override;
    float getEyeHeight() override;
    virtual int getTalkInterval();
    void playLivingSound();
    void onEntityUpdate() override;
    void spawnExplosionParticle();
    void updateRidden() override;
    void setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i) override;
    void onUpdate() override;

    virtual void heal(int i);
    virtual int getMaxHealth() = 0;
    int getEntityHealth();
    void setEntityHealth(int i);
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void performHurtAnimation() override;
    virtual int getTotalArmorValue();
    void knockBack(Entity* entity, int i, double d, double d1);
    virtual void onDeath(DamageSource* damagesource);
    virtual void moveEntityWithHeading(float f, float f1);
    virtual bool isOnLadder();
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    bool isEntityAlive() override;
    virtual bool canBreatheUnderwater();
    void func_46010_f(float f);
    void func_46003_g(bool flag);
    float func_46013_aQ();
    virtual void onLivingUpdate();
    virtual bool isBlocking();
    virtual int getVerticalFaceSpeed(); // virtual: EntitySlime overrides to 0 (Java declares it virtual)
    void faceEntity(Entity* entity, float f, float f1);
    bool hasCurrentTarget();
    Entity* getCurrentTarget();
    void setCurrentTarget(Entity* entity);
    void onEntityDeath();
    virtual bool getCanSpawnHere();
    virtual void finalizeMobSpawn(); // console: run after a spawn egg creates the mob
    float getSwingProgress(float f);
    void swing();
    RevisionEngine::util::Vec3D* getPosition(float f);
    RevisionEngine::util::Vec3D* getLookVec() override;
    RevisionEngine::util::Vec3D* getLook(float f);
    float func_35159_aC();
    RevisionEngine::util::MovingObjectPosition* rayTrace(double d, float f);
    RevisionEngine::util::MovingObjectPosition* rayTrace(double d, float f, bool includeLiquid);
    int getMaxSpawnedInChunk();
    virtual ItemStack* getHeldItem();
    void handleHealthUpdate(std::int8_t byte0) override;
    virtual bool isPlayerSleeping();
    virtual int getItemIcon(ItemStack* itemstack, int i);
    void func_40112_aN();
    std::vector<PotionEffect*> func_40118_aO();
    virtual std::string getTranslatedEntityName();
    EntityLiving* getAttackingEntity();
    CombatTracker* getCombatTracker() const { return combatTracker; }
    bool isPotionActive(Potion* potion);
    PotionEffect* getActivePotionEffect(Potion* potion);
    void addPotionEffect(PotionEffect* potioneffect);
    virtual bool func_40126_a(PotionEffect* potioneffect);
    bool isEntityUndead();
    void removePotionEffect(int i);
    void teleportToLocation(double d, double d1, double d2);
    virtual bool isChild();
    virtual EnumCreatureAttribute getCreatureAttribute() const;
    void func_41005_b(ItemStack* itemstack);

protected:
    virtual void entityInit() override;
    virtual void onDeathUpdate(); // virtual so mob subclasses can hook the death animation (Java declares it virtual)
    virtual int decreaseAirSupply(int i);
    virtual int getExperiencePoints(EntityPlayer* entityplayer);
    virtual bool isPlayer();
    void setSize(float f, float f1) override;
    virtual void func_40125_g(int i);
    int applyArmorCalculations(DamageSource* damagesource, int i);
    virtual int applyPotionDamageCalculations(DamageSource* damagesource, int i);
    virtual void damageEntity(DamageSource* damagesource, int i);
    virtual float getSoundVolume(); // virtual so mobs can customize loudness (Java declares it virtual)
    virtual std::string getLivingSound();
    virtual std::string getHurtSound();
    virtual std::string getDeathSound();
    virtual void dropFewItems(bool flag, int i); // virtual so mobs can customize drops (Java declares it virtual)
    virtual int getDropItemId(); // virtual so mobs can customize drops (Java declares it virtual)
    void fall(float f) override;
    bool func_46006_aR();
    virtual bool func_44001_ad();
    virtual bool isMovementBlocked();
    virtual void jump();
    virtual bool canDespawn();
    virtual void despawnEntity();
    void func_46014_aS();
    virtual void updateEntityActionState();
    void kill() override;
    void updatePotionEffects();
    void onNewPotionEffect(PotionEffect* potioneffect);
    void onChangedPotionEffect(PotionEffect* potioneffect);
    void onFinishedPotionEffect(PotionEffect* potioneffect);

protected:
    virtual float getSpeedModifier();

    int health;
    int carryoverDamage;
    bool unused_flag;
    int experienceValue;
    EntityPlayer* attackingPlayer;
    int recentlyHit;
    CombatTracker* combatTracker;
    EntityLiving* entityLivingToAttack;
    int revengeTargetTime;
    EntityLiving* field_46020_bQ;
    EntityAITasks* field_46019_bU;
    std::map<int, PotionEffect*> activePotionsMap;
    int newPosRotationIncrements;
    double newPosX;
    double newPosY;
    double newPosZ;
    double newRotationYaw;
    double newRotationPitch;
    int naturalArmorRating;
    int entityAge;
    float moveStrafing;
    float moveForward;
    float randomYawVelocity;
    bool isJumping;
    float defaultPitch;
    float moveSpeed;
    int numTicksToChaseTarget;

private:
    float getSoundPitch();
    float updateRotation(float f, float f1, float f2);

    int livingSoundTime;
    bool field_39001_b;
    int field_39002_c;
    int field_39003_d;
    Entity* currentTarget;
    EntityLookHelper* field_46017_d;
    EntityMoveHelper* field_46018_e;
    EntityJumpHelper* field_46021_am;
    INavigate* field_46022_an;
};

} // namespace RevisionEngine

