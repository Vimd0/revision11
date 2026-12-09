#pragma once

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class Block;
class Entity;
class EntityPlayer;
class ItemStack;
class World;

// The base class provides default implementations for most methods; concrete
// subclasses PlayerControllerSP (survival) and PlayerControllerCreative
// (creative) override the ones that differ.
class PlayerController
{
public:
    explicit PlayerController(client::Minecraft* minecraft);

    virtual ~PlayerController() = default;

    virtual void onWorldChange(World* world);

    virtual void clickBlock(int i, int j, int k, int l) = 0;
    virtual bool onPlayerDestroyBlock(int i, int j, int k, int l);
    virtual void onPlayerDamageBlock(int i, int j, int k, int l) = 0;
    virtual void resetBlockRemoving() = 0;
    virtual void setPartialTime(float f);
    virtual float getBlockReachDistance() = 0;
    virtual bool sendUseItem(EntityPlayer* entityplayer, World* world, ItemStack* itemstack);
    virtual void flipPlayer(EntityPlayer* entityplayer);
    virtual void updateController();
    virtual bool shouldDrawHUD() = 0;
    virtual void func_6473_b(EntityPlayer* entityplayer);
    virtual bool onPlayerRightClick(EntityPlayer* entityplayer, World* world, ItemStack* itemstack, int i, int j, int k, int l) = 0;
    virtual EntityPlayer* createPlayer(World* world);
    virtual void interactWithEntity(EntityPlayer* entityplayer, Entity* entity);
    virtual void attackEntity(EntityPlayer* entityplayer, Entity* entity);
    virtual ItemStack* windowClick(int i, int j, int k, bool flag, EntityPlayer* entityplayer);
    virtual void func_20086_a(int i, EntityPlayer* entityplayer);
    virtual void func_40593_a(int i, int j);
    virtual bool func_35643_e();
    virtual void onStoppedUsingItem(EntityPlayer* entityplayer);
    virtual bool func_35642_f();
    virtual bool func_35641_g();
    virtual bool isInCreativeMode();
    virtual bool extendedReach();
    virtual void func_35637_a(ItemStack* itemstack, int i);
    virtual void func_35639_a(ItemStack* itemstack);

    client::Minecraft* const mc;
    bool isInTestMode;
};

} // namespace RevisionEngine

