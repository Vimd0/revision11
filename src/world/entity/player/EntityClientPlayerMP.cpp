#include "world/entity/player/EntityClientPlayerMP.h"

#include "client/Minecraft.h"
#include "world/entity/DamageSource.h"
#include "network/NetClientHandler.h"
#include "network/packet/Packet9Respawn.h"
#include "network/packet/Packet10Flying.h"
#include "network/packet/Packet11PlayerPosition.h"
#include "network/packet/Packet12PlayerLook.h"
#include "network/packet/Packet13PlayerLookMove.h"
#include "network/packet/Packet14BlockDig.h"
#include "network/packet/Packet18Animation.h"
#include "network/packet/Packet19EntityAction.h"
#include "network/packet/Packet3Chat.h"
#include "network/packet/Packet101CloseWindow.h"
#include "stats/StatBase.h"
#include "world/inventory/Container.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"
using RevisionEngine::util::MathHelper;

namespace RevisionEngine
{

EntityClientPlayerMP::EntityClientPlayerMP(client::Minecraft* minecraft, World* world, Session* session, NetClientHandler* netclienthandler) : EntityPlayerSP(minecraft, world, session, 0), sendQueue(netclienthandler), inventoryUpdateTickCounter(0), field_21093_bH(false), oldPosX(0.0), field_9378_bz(0.0), oldPosY(0.0), oldPosZ(0.0), oldRotationYaw(0.0f), oldRotationPitch(0.0f), field_9382_bF(false), field_35227_cs(false), wasSneaking(false), field_12242_bI(0)
{
}

bool EntityClientPlayerMP::attackEntityFrom(DamageSource*, int)
{
    return false;
}

void EntityClientPlayerMP::heal(int)
{
}

void EntityClientPlayerMP::onUpdate()
{
    if (!worldObj->blockExists(MathHelper::floor_double(posX), worldObj->worldHeight / 2, MathHelper::floor_double(posZ)))
    {
        return;
    }
    EntityPlayerSP::onUpdate();
    onUpdate2();
}

void EntityClientPlayerMP::onUpdate2()
{
    if (inventoryUpdateTickCounter++ == 20)
    {
        sendInventoryChanged();
        inventoryUpdateTickCounter = 0;
    }
    bool flag = isSprinting();
    if (flag != wasSneaking)
    {
        if (flag)
        {
            sendQueue->addToSendQueue(new Packet19EntityAction(this, 4));
        }
        else
        {
            sendQueue->addToSendQueue(new Packet19EntityAction(this, 5));
        }
        wasSneaking = flag;
    }
    bool flag1 = isSneaking();
    if (flag1 != field_35227_cs)
    {
        if (flag1)
        {
            sendQueue->addToSendQueue(new Packet19EntityAction(this, 1));
        }
        else
        {
            sendQueue->addToSendQueue(new Packet19EntityAction(this, 2));
        }
        field_35227_cs = flag1;
    }
    double d = posX - oldPosX;
    double d1 = boundingBox->minY - field_9378_bz;
    double d2 = posY - oldPosY;
    double d3 = posZ - oldPosZ;
    double d4 = rotationYaw - oldRotationYaw;
    double d5 = rotationPitch - oldRotationPitch;
    bool flag2 = d1 != 0.0 || d2 != 0.0 || d != 0.0 || d3 != 0.0;
    bool flag3 = d4 != 0.0 || d5 != 0.0;
    if (ridingEntity != nullptr)
    {
        if (flag3)
        {
            sendQueue->addToSendQueue(new Packet11PlayerPosition(motionX, -999.0, -999.0, motionZ, onGround));
        }
        else
        {
            sendQueue->addToSendQueue(new Packet13PlayerLookMove(motionX, -999.0, -999.0, motionZ, rotationYaw, rotationPitch, onGround));
        }
        flag2 = false;
    }
    else if (flag2 && flag3)
    {
        sendQueue->addToSendQueue(new Packet13PlayerLookMove(posX, boundingBox->minY, posY, posZ, rotationYaw, rotationPitch, onGround));
        field_12242_bI = 0;
    }
    else if (flag2)
    {
        sendQueue->addToSendQueue(new Packet11PlayerPosition(posX, boundingBox->minY, posY, posZ, onGround));
        field_12242_bI = 0;
    }
    else if (flag3)
    {
        sendQueue->addToSendQueue(new Packet12PlayerLook(rotationYaw, rotationPitch, onGround));
        field_12242_bI = 0;
    }
    else
    {
        sendQueue->addToSendQueue(new Packet10Flying(onGround));
        if (field_9382_bF != onGround || field_12242_bI > 200)
        {
            field_12242_bI = 0;
        }
        else
        {
            field_12242_bI++;
        }
    }
    field_9382_bF = onGround;
    if (flag2)
    {
        oldPosX = posX;
        field_9378_bz = boundingBox->minY;
        oldPosY = posY;
        oldPosZ = posZ;
    }
    if (flag3)
    {
        oldRotationYaw = rotationYaw;
        oldRotationPitch = rotationPitch;
    }
}

void EntityClientPlayerMP::dropCurrentItem()
{
    sendQueue->addToSendQueue(new Packet14BlockDig(4, 0, 0, 0, 0));
}

void EntityClientPlayerMP::sendInventoryChanged()
{
}

void EntityClientPlayerMP::joinEntityItemWithWorld(EntityItem* entityitem)
{
    (void)entityitem;
}

void EntityClientPlayerMP::sendChatMessage(const std::string& s)
{
    sendQueue->addToSendQueue(new Packet3Chat(s));
}

void EntityClientPlayerMP::swingItem()
{
    EntityPlayer::swingItem();
    sendQueue->addToSendQueue(new Packet18Animation(this, 1));
}

void EntityClientPlayerMP::respawnPlayer()
{
    sendInventoryChanged();
    sendQueue->addToSendQueue(new Packet9Respawn(static_cast<std::int8_t>(dimension), static_cast<std::int8_t>(worldObj->difficultySetting), worldObj->getWorldSeed(), worldObj->getWorldInfo()->func_46133_t(), worldObj->worldHeight, 0));
}

void EntityClientPlayerMP::damageEntity(DamageSource*, int i)
{
    setEntityHealth(getEntityHealth() - i);
}

void EntityClientPlayerMP::closeScreen()
{
    sendQueue->addToSendQueue(new Packet101CloseWindow(craftingInventory->windowId));
    inventory->setItemStack(nullptr);
    EntityPlayerSP::closeScreen();
}

void EntityClientPlayerMP::setHealth(int i)
{
    if (field_21093_bH)
    {
        EntityPlayerSP::setHealth(i);
    }
    else
    {
        setEntityHealth(i);
        field_21093_bH = true;
    }
}

void EntityClientPlayerMP::addStat(StatBase* statbase, int i)
{
    if (statbase == nullptr)
    {
        return;
    }
    if (statbase->isIndependent)
    {
        EntityPlayer::addStat(statbase, i);
    }
}

void EntityClientPlayerMP::incrementStat(StatBase* statbase, int i)
{
    if (statbase == nullptr)
    {
        return;
    }
    if (!statbase->isIndependent)
    {
        EntityPlayerSP::addStat(statbase, i);
    }
}

} // namespace RevisionEngine
