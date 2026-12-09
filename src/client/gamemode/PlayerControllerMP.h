#pragma once

#include "client/gamemode/PlayerController.h"

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class EntityPlayer;
class NetClientHandler;
class World;

// Multiplayer controller that sends block and inventory actions to the server.
class PlayerControllerMP : public PlayerController
{
public:
    PlayerControllerMP(client::Minecraft* minecraft, NetClientHandler* netclienthandler);

    void setCreative(bool flag);

    void flipPlayer(EntityPlayer* entityplayer) override;
    bool shouldDrawHUD() override;
    bool onPlayerDestroyBlock(int i, int j, int k, int l) override;
    void clickBlock(int i, int j, int k, int l) override;
    void resetBlockRemoving() override;
    void onPlayerDamageBlock(int i, int j, int k, int l) override;
    void setPartialTime(float f) override;
    float getBlockReachDistance() override;
    void onWorldChange(World* world) override;
    void updateController() override;
    bool onPlayerRightClick(EntityPlayer* entityplayer, World* world, ItemStack* itemstack, int i, int j, int k, int l) override;
    bool sendUseItem(EntityPlayer* entityplayer, World* world, ItemStack* itemstack) override;
    EntityPlayer* createPlayer(World* world) override;
    void attackEntity(EntityPlayer* entityplayer, Entity* entity) override;
    void interactWithEntity(EntityPlayer* entityplayer, Entity* entity) override;
    ItemStack* windowClick(int i, int j, int k, bool flag, EntityPlayer* entityplayer) override;
    void func_40593_a(int i, int j) override;
    void func_35637_a(ItemStack* itemstack, int i) override;
    void func_35639_a(ItemStack* itemstack) override;
    void func_20086_a(int i, EntityPlayer* entityplayer) override;
    void onStoppedUsingItem(EntityPlayer* entityplayer) override;
    bool func_35642_f() override;
    bool func_35641_g() override;
    bool isInCreativeMode() override;
    bool extendedReach() override;

private:
    void syncCurrentPlayItem();

    int currentBlockX;
    int currentBlockY;
    int currentblockZ;
    float curBlockDamageMP;
    float prevBlockDamageMP;
    float stepSoundTickCounter;
    int blockHitDelay;
    bool isHittingBlock;
    bool creativeMode;
    NetClientHandler* netClientHandler;
    int currentPlayerItem;
};

} // namespace RevisionEngine