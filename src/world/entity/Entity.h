#pragma once

#include <cstdint>
#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
class NBTTagList;
}

namespace RevisionEngine::util
{
class AxisAlignedBB;
class Random;
class Vec3D;
}

namespace RevisionEngine
{

class DataWatcher;
class DamageSource;
class EntityItem;
class EntityLightningBolt;
class EntityLiving;
class EntityPlayer;
class ItemStack;
class Material;
class World;

// Base class for every object that lives and moves in a world.
class Entity
{
public:
    int entityId;
    double renderDistanceWeight;
    bool preventEntitySpawning;
    Entity* riddenByEntity;
    Entity* ridingEntity;
    World* worldObj;
    double prevPosX;
    double prevPosY;
    double prevPosZ;
    double posX;
    double posY;
    double posZ;
    double motionX;
    double motionY;
    double motionZ;
    float rotationYaw;
    float rotationPitch;
    float prevRotationYaw;
    float prevRotationPitch;
    RevisionEngine::util::AxisAlignedBB* const boundingBox;
    bool onGround;
    bool isCollidedHorizontally;
    bool isCollidedVertically;
    bool isCollided;
    bool velocityChanged;
    bool isInWeb;
    bool field_9293_aM;
    bool isDead;
    float yOffset;
    float width;
    float height;
    float prevDistanceWalkedModified;
    float distanceWalkedModified;
    float fallDistance;
    double lastTickPosX;
    double lastTickPosY;
    double lastTickPosZ;
    float ySize;
    float stepHeight;
    bool noClip;
    float entityCollisionReduction;
    RevisionEngine::util::Random* const rand;
    int ticksExisted;
    int fireResistance;
    int heartsLife;
    std::string skinUrl;
    std::string cloakUrl;
    bool immuneToFire;
    DataWatcher* const dataWatcher;
    bool addedToChunk;
    int chunkCoordX;
    int chunkCoordY;
    int chunkCoordZ;
    int serverPosX;
    int serverPosY;
    int serverPosZ;
    bool ignoreFrustumCheck;
    bool isAirBorne;

    explicit Entity(World* world);
    virtual ~Entity();

    DataWatcher* getDataWatcher();
    bool equals(const Entity& obj) const;
    int hashCode() const;

    virtual void setEntityDead(); // virtual: EntitySlime overrides to split on death (Java declares it virtual)
    void setPosition(double d, double d1, double d2);
    void setAngles(float f, float f1);
    virtual void onUpdate();
    virtual void onEntityUpdate();
    void setFire(int i);
    void extinguish();
    virtual bool isOffsetPositionInLiquid(double d, double d1, double d2);
    virtual void moveEntity(double d, double d1, double d2);
    virtual RevisionEngine::util::AxisAlignedBB* getBoundingBox();
    bool isImmuneToFire();
    virtual bool isWet();
    virtual bool isInWater(); // virtual: EntitySquid overrides (Java declares it virtual)
    virtual bool handleWaterMovement();
    bool isInsideOfMaterial(Material* material);
    virtual float getEyeHeight();
    virtual bool handleLavaMovement(); // virtual: EntityMagmaCube overrides to false (Java declares it virtual)
    void moveFlying(float f, float f1, float f2);
    virtual int getEntityBrightnessForRender(float f);
    virtual float getEntityBrightness(float f);
    void setWorld(World* world);
    void setPositionAndRotation(double d, double d1, double d2, float f, float f1);
    void setLocationAndAngles(double d, double d1, double d2, float f, float f1);
    float getDistanceToEntity(Entity* entity);
    double getDistanceSq(double d, double d1, double d2);
    double getDistance(double d, double d1, double d2);
    double getDistanceSqToEntity(Entity* entity);
    virtual void onCollideWithPlayer(EntityPlayer* entityplayer);
    virtual void applyEntityCollision(Entity* entity);
    virtual void addVelocity(double d, double d1, double d2);
    virtual bool attackEntityFrom(DamageSource* damagesource, int i);
    virtual bool canAttackWithItem();
    virtual bool func_85031_j(Entity* entity);
    virtual bool canBeCollidedWith();
    virtual bool canBePushed();
    virtual void addToPlayerScore(Entity* entity, int i);
    virtual bool isInRangeToRenderVec3D(RevisionEngine::util::Vec3D* vec3d);
    virtual bool isInRangeToRenderDist(double d);
    virtual std::string getEntityTexture();
    virtual bool addEntityID(RevisionEngine::nbt::NBTTagCompound* nbttagcompound);
    virtual void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound);
    virtual void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound);
    virtual float getShadowSize();
    EntityItem* dropItem(int i, int j);
    EntityItem* dropItemWithOffset(int i, int j, float f);
    EntityItem* entityDropItem(ItemStack* itemstack, float f);
    virtual     bool isEntityAlive();
    virtual bool isEntityInsideOpaqueBlock();
    virtual bool interact(EntityPlayer* entityplayer);
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBox(Entity* entity);
    virtual void updateRidden();
    virtual void updateRiderPosition();
    virtual double getYOffset();
    virtual double getMountedYOffset();
    void mountEntity(Entity* entity);
    virtual void setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i);
    float getCollisionBorderSize();
    virtual RevisionEngine::util::Vec3D* getLookVec();
    virtual void setInPortal();
    virtual void setVelocity(double d, double d1, double d2);
    virtual void handleHealthUpdate(std::int8_t byte0);
    virtual void performHurtAnimation();
    virtual void updateCloak();
    virtual void outfitWithItem(int i, int j, int k);
    virtual bool isBurning(); // virtual: EntityMagmaCube overrides to hide fire (Java declares it virtual)
    bool isRiding();
    virtual bool isSneaking();
    virtual bool isSprinting();
    virtual void setSprinting(bool flag);
    bool isEating();
    void setEating(bool flag);
    int getAir();
    void setAir(int i);
    virtual void onStruckByLightning(EntityLightningBolt* entitylightningbolt);
    virtual void onKillEntity(EntityLiving* entityliving);
    virtual void setInWeb();
    virtual Entity** getParts();
    virtual bool isEntityEqual(Entity* entity);
    virtual const std::string getEntityString();
    virtual std::string getTranslatedEntityName(); // Java 1.5.2 getTranslatedEntityName: virtual; EntityLiving maps to "entity.<type>.name" and EntityPlayer returns the username.

protected:
    virtual void entityInit() = 0;
    virtual void preparePlayerToSpawn();
    virtual void setSize(float f, float f1);
    void setRotation(float f, float f1);
    void setOnFireFromLava();
    virtual void kill();
    virtual void func_41002_a(int i, int j, int k, int l); // virtual: EntitySilverfish overrides to play a step sound (Java declares it virtual). This was unused.
    virtual bool canTriggerWalking();
    virtual void updateFallState(double d, bool flag);
    virtual void dealFireDamage(int i);
    virtual void fall(float f);
    void setBeenAttacked();
    bool isEntityInvulnerable() const;
    virtual void readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) = 0;
    virtual void writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) = 0;
    RevisionEngine::nbt::NBTTagList* newDoubleNBTList(const double* ad, int length);
    RevisionEngine::nbt::NBTTagList* newFloatNBTList(const float* af, int length);
    bool getFlag(int i);
    void setFlag(int i, bool flag);
    virtual bool pushOutOfBlocks(double d, double d1, double d2);

private:
    static int nextEntityID;
    int fire;
    bool invulnerable;
    bool inWater;
    bool firstUpdate;
    double entityRiderPitchDelta;
    double entityRiderYawDelta;
    int nextStepDistance;
};

} // namespace RevisionEngine
