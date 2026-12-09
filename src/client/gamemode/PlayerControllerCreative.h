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

// Creative-mode controller: instant block breaks and flight abilities.
class PlayerControllerCreative : public PlayerController
{
public:
    explicit PlayerControllerCreative(client::Minecraft* minecraft);

    static void enableAbilities(EntityPlayer* entityplayer);
    static void disableAbilities(EntityPlayer* entityplayer);
    static void clickBlockCreative(client::Minecraft* minecraft, PlayerController* playercontroller, int i, int j, int k, int l);

    void func_6473_b(EntityPlayer* entityplayer) override;
    void updateController() override;
    bool onPlayerRightClick(EntityPlayer* entityplayer, World* world, ItemStack* itemstack, int i, int j, int k, int l) override;
    void clickBlock(int i, int j, int k, int l) override;
    void onPlayerDamageBlock(int i, int j, int k, int l) override;
    void resetBlockRemoving() override;
    bool shouldDrawHUD() override;
    float getBlockReachDistance() override;
    bool func_35641_g() override;
    bool isInCreativeMode() override;
    bool extendedReach() override;

private:
    int field_35647_c;
};

} // namespace RevisionEngine

