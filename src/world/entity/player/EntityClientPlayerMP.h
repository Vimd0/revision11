#pragma once

#include "world/entity/player/EntityPlayerSP.h"

#include <cstdint>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class EntityItem;
class NetClientHandler;
class Session;
class World;

// Client player for a remote or LAN server.
class EntityClientPlayerMP : public EntityPlayerSP
{
public:
    NetClientHandler* sendQueue;

    EntityClientPlayerMP(client::Minecraft* minecraft, World* world, Session* session, NetClientHandler* netclienthandler);
    ~EntityClientPlayerMP() override = default;

    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void heal(int i) override;
    void onUpdate() override;
    void onUpdate2();
    void dropCurrentItem() override;
    void sendInventoryChanged();
    void sendChatMessage(const std::string& s) override;
    void swingItem() override;
    void respawnPlayer() override;
    void closeScreen() override;
    void setHealth(int i) override;
    void addStat(StatBase* statbase, int i) override;
    void incrementStat(StatBase* statbase, int i);

protected:
    void joinEntityItemWithWorld(EntityItem* entityitem) override;
    void damageEntity(DamageSource* damagesource, int i) override;

private:
    int inventoryUpdateTickCounter;
    bool field_21093_bH;
    double oldPosX;
    double field_9378_bz;
    double oldPosY;
    double oldPosZ;
    float oldRotationYaw;
    float oldRotationPitch;
    bool field_9382_bF;
    bool field_35227_cs;
    bool wasSneaking;
    int field_12242_bI;
};

} // namespace RevisionEngine