#pragma once

#include "world/entity/player/EntityPlayer.h"
#include "client/MouseFilter.h"

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class MovementInput;
class Session;
class TileEntitySign;
class World;

// Client player in a single-player or integrated world.
class EntityPlayerSP : public EntityPlayer
{
public:
    MovementInput* movementInput;
    client::Minecraft* mc;
    int sprintToggleTimer;
    int sprintingTicksLeft;
    float renderArmYaw;
    float renderArmPitch;
    float prevRenderArmYaw;
    float prevRenderArmPitch;

    EntityPlayerSP(client::Minecraft* minecraft, World* world, Session* session, int i);
    ~EntityPlayerSP() override = default;

    void moveEntity(double d, double d1, double d2) override;
    void updateEntityActionState() override;
    bool func_44001_ad() override;
    void onLivingUpdate() override;
    void func_40182_b(int i) override;
    float getFOVMultiplier();
    void writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void closeScreen() override;
    void displayGUIChest(IInventory* iinventory) override;
    void displayWorkbenchGUI(int i, int j, int k) override;
    void displayGUIEnchantment(int i, int j, int k) override;
    void displayGUIFurnace(IInventory* iinventory) override;
    void displayStonecutterGUI(int i, int j, int k) override;
    void displayGUIDispenser(IInventory* iinventory) override;
    void displayGUIEditSign(TileEntitySign* tileentitysign) override;
    void displayGUIBrewingStand(IInventory* iinventory) override;
    void onCriticalHit(Entity* entity) override;
    void func_40183_c(Entity* entity) override;
    void onItemPickup(Entity* entity, int i) override;
    virtual void sendChatMessage(const std::string& s);
    bool isSneaking() override;
    virtual void setHealth(int i) override;
    void respawnPlayer() override;
    void func_6420_o() override;
    void addChatMessage(const std::string& s) override;
    void sendPlayerAbilities() override;
    void addStat(StatBase* statbase, int i) override;
    bool pushOutOfBlocks(double d, double d1, double d2) override;
    void setSprinting(bool flag) override;
    void setXPStats(float f, int i, int j) override;

private:
    bool isBlockTranslucent(int i, int j, int k);

    int autoJumpTicks = 0;

    RevisionEngine::util::MouseFilter field_21903_bJ;
    RevisionEngine::util::MouseFilter field_21904_bK;
    RevisionEngine::util::MouseFilter field_21902_bL;
};

} // namespace RevisionEngine

