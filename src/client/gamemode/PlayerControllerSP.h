#pragma once

#include "client/gamemode/PlayerController.h"

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class EntityPlayer;
class World;

// Single-player controller that edits the local world directly.
class PlayerControllerSP : public PlayerController
{
public:
    explicit PlayerControllerSP(client::Minecraft* minecraft);

    void flipPlayer(EntityPlayer* entityplayer) override;
    bool shouldDrawHUD() override;
    bool onPlayerDestroyBlock(int i, int j, int k, int l) override;
    void clickBlock(int i, int j, int k, int l) override;
    void resetBlockRemoving() override;
    void onPlayerDamageBlock(int i, int j, int k, int l) override;
    void setPartialTime(float f) override;
    float getBlockReachDistance() override;
    void onWorldChange(World* world) override;
    EntityPlayer* createPlayer(World* world) override;
    void updateController() override;
    bool onPlayerRightClick(EntityPlayer* entityplayer, World* world, ItemStack* itemstack, int i, int j, int k, int l) override;
    bool func_35642_f() override;

private:
    int curBlockX;
    int curBlockY;
    int curBlockZ;
    float curBlockDamage;
    float prevBlockDamage;
    float blockDestroySoundCounter;
    int blockHitWait;
};

} // namespace RevisionEngine

