#pragma once

#include "network/command/ICommandSender.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/EnumStatus.h"

#include <cstdint>
#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class Block;
class ChunkCoordinates;
class Container;
class DamageSource;
class EntityFishHook;
class EntityItem;
class FoodStats;
class IInventory;
class InventoryPlayer;
class ItemStack;
class PlayerCapabilities;
class StatBase;
class TileEntitySign;
class World;
// Player entity shared by the client and the server.
class EntityPlayer : public EntityLiving, public ICommandSender
{
public:
    InventoryPlayer* inventory;
    Container* inventorySlots;
    Container* craftingInventory;
    EntityFishHook* fishEntity;
    FoodStats* foodStats;
    int flyToggleTimer;
    int flySprintTicks;
    float rawMoveForward = 0.0f;
    float aimX = 0.0f;
    float aimY = 0.0f;
    float aimZ = 1.0f;
    std::int8_t unusedByte;
    int score;
    int playerNumber = 0;
    int skinSelection = -1;
    int skinId = 1;
    float prevCameraYaw = 0.0f;
    float cameraYaw = 0.0f;
    bool isSwinging;
    int swingProgressInt;
    void applySkin();
    void setPlayerNumber(int number);
    int getPlayerNumber() const;
    void setSkinSelection(int selection);
    void setNetworkSkin(int skin);
    int getSkinId() const;
    std::string username;
    int dimension = 0;
    std::string playerCloakUrl;
    int xpCooldown;
    double field_20066_r;
    double field_20065_s;
    double field_20064_t;
    double field_20063_u;
    double field_20062_v;
    double field_20061_w;
    bool sleeping = false;
    ChunkCoordinates* bedChunkCoordinates;

    bool hasDeathPoint;
    int deathPointX;
    int deathPointY;
    int deathPointZ;
    int deathPointDimension;
    long long deathPointTime;
    ChunkCoordinates* getPlayerSpawnCoordinate() const { return playerSpawnCoordinate; }
    float field_22063_x;
    float field_22062_y;
    float field_22061_z;
    PlayerCapabilities* capabilities;
    int playerLevel;
    int totalXP;
    float currentXP;
    int timeUntilPortal;
    bool inPortal;
    float timeInPortal;
    float prevTimeInPortal;
    ItemStack* itemInUse;
    int itemInUseCount;
    float speedOnGround;
    float speedInAir;

    explicit EntityPlayer(World* world);
    ~EntityPlayer() override = default;

    int getMaxHealth() override;
    ItemStack* getItemInUse();
    int func_35205_Y();
    bool isUsingItem();
    int getItemInUseDuration();
    void stopUsingItem();
    void clearItemInUse();
    bool isBlocking() override;
    void onUpdate() override;
    void handleHealthUpdate(std::int8_t byte0) override;
    void updateCloak() override;
    void updateRidden() override;
    int getScore();
    void onDeath(DamageSource* damagesource) override;
    void addToPlayerScore(Entity* entity, int i) override;
    float getCurrentPlayerStrVsBlock(Block* block);
    bool canHarvestBlock(Block* block);
    virtual void displayGUIChest(IInventory* iinventory);
    virtual void displayGUIEnchantment(int i, int j, int k);
    virtual void displayGUIFurnace(IInventory* iinventory);
    virtual void displayStonecutterGUI(int i, int j, int k);
    virtual void displayGUIDispenser(IInventory* iinventory);
    virtual void displayGUIEditSign(TileEntitySign* tileentitysign);
    virtual void displayGUIBrewingStand(IInventory* iinventory);
    virtual void displayWorkbenchGUI(int i, int j, int k);
    virtual void onItemPickup(Entity* entity, int i);
    virtual void dropCurrentItem();
    void dropPlayerItem(ItemStack* itemstack);
    void dropPlayerItemWithRandomChoice(ItemStack* itemstack, bool flag);
    float getEyeHeight() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    int getTotalArmorValue() override;
    void useCurrentItemOnEntity(Entity* entity);
    ItemStack* getCurrentEquippedItem();
    void destroyCurrentEquippedItem();
    double getYOffset() override;
    virtual void swingItem();
    void attackTargetEntityWithCurrentItem(Entity* entity);
    virtual void onCriticalHit(Entity* entity);
    virtual void func_40183_c(Entity* entity);
    virtual void closeScreen();
    virtual void respawnPlayer();
    virtual void func_6420_o() = 0;
    void onItemStackChanged(ItemStack* itemstack);
    bool isEntityInsideOpaqueBlock() override;
    EnumStatus sleepInBedAt(int i, int j, int k);
    void wakeUpPlayer(bool flag, bool flag1, bool flag2);
    static ChunkCoordinates* verifyRespawnCoordinates(World* world, ChunkCoordinates* chunkcoordinates);
    float getBedOrientationInDegrees();
    bool isPlayerSleeping() override;
    bool isPlayerFullyAsleep();
    int getSleepTimer();
    virtual void addChatMessage(const std::string& s);
    virtual void sendPlayerAbilities();
    virtual void setHealth(int i);

    std::string getCommandSenderName() const override;
    std::string getTranslatedEntityName() override;
    void sendChatToPlayer(const std::string& s) override;
    bool canCommandSenderUseCommand(int level, const std::string& commandName) override;
    ChunkCoordinates getPlayerCoordinates() const override;
    World* getEntityWorld() const override;
    virtual void setXPStats(float f, int i, int j);
    ChunkCoordinates* getPlayerSpawnCoordinate();
    void setPlayerSpawnCoordinate(ChunkCoordinates* chunkcoordinates);
    void triggerAchievement(StatBase* statbase);
    virtual void addStat(StatBase* statbase, int i);
    void moveEntityWithHeading(float f, float f1) override;
    void addMovementStat(double d, double d1, double d2);
    bool usesConsoleInteractions() const;
    bool usesConsoleFlight() const;
    int getItemIcon(ItemStack* itemstack, int i) override;
    void setInPortal() override;
    void increaseXP(int i);
    void decreaseLevel(int i);
    int xpBarCap();
    void addExhaustion(float f);
    FoodStats* getFoodStats();
    bool canEat(bool flag);
    bool shouldHeal();
    void setItemInUse(ItemStack* itemstack, int i);
    bool canPlayerEdit(int i, int j, int k);
    virtual void func_40182_b(int i);
    void copyPlayer(EntityPlayer* entityplayer, bool keepEverything);
    void preparePlayerToSpawn() override;

protected:
    void entityInit() override;
    bool isMovementBlocked() override;
    virtual void joinEntityItemWithWorld(EntityItem* entityitem);
    void updateEntityActionState() override;
    void onLivingUpdate() override;
    int decreaseAirSupply(int i) override;
    void readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    virtual void resetHeight();
    int applyPotionDamageCalculations(DamageSource* damagesource, int i) override;
    bool isPVPEnabled();
    void func_40125_g(int i) override;
    void damageEntity(DamageSource* damagesource, int i) override;
    void jump() override;
    void fall(float f) override;
    void onKillEntity(EntityLiving* entityliving) override;
    int getExperiencePoints(EntityPlayer* entityplayer) override;
    bool isPlayer() override;

private:
    void func_35201_a(ItemStack* itemstack, int i);
    void func_35208_ae();
    int func_35202_aE();
    void collideWithPlayer(Entity* entity);
    void func_22052_e(int i);
    bool isInBed();
    void spawnSprintFootprints();
    void addMountedMovementStat(double d, double d1, double d2);
    void increaseLevel();
    void alertWolves(EntityLiving* entityliving, bool flag);

    int sleepTimer;
    int lastFootprintDistance;
    bool footprintOnRight;
    ChunkCoordinates* playerSpawnCoordinate;
    ChunkCoordinates* startMinecartRidingCoordinate;
};

} // namespace RevisionEngine

