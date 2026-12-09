#include "network/NetClientHandler.h"

#include "world/level/block/Block.h"
#include "client/Minecraft.h"
#include "client/GameSettings.h"
#include "client/Session.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/Entity.h"
#include "world/entity/projectile/EntityArrow.h"
#include "world/entity/item/EntityBoat.h"
#include "world/entity/player/EntityClientPlayerMP.h"
#include "world/entity/projectile/EntityEgg.h"
#include "world/entity/EntityEnderCrystal.h"
#include "world/entity/projectile/EntityEnderEye.h"
#include "world/entity/projectile/EntityEnderPearl.h"
#include "world/entity/item/EntityFallingSand.h"
#include "world/entity/EntityItemFrame.h"
#include "world/entity/projectile/EntityFireball.h"
#include "world/entity/projectile/EntityDragonFireball.h"
#include "world/entity/projectile/EntityFishHook.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/EntityLightningBolt.h"
#include "world/entity/EntityList.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/item/EntityMinecart.h"
#include "world/entity/player/EntityOtherPlayerMP.h"
#include "world/entity/EntityPainting.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "world/entity/projectile/EntityPotion.h"
#include "world/entity/projectile/EntitySmallFireball.h"
#include "world/entity/projectile/EntitySnowball.h"
#include "world/entity/item/EntityTNTPrimed.h"
#include "world/entity/EntityXPOrb.h"
#include "world/entity/player/FoodStats.h"
#include "client/gamemode/PlayerControllerCreative.h"
#include "client/gamemode/PlayerControllerMP.h"
#include "world/item/potion/PotionEffect.h"
#include "client/gui/screens/GuiDisconnected.h"
#include "client/gui/screens/GuiMultiplayer.h"
#include "client/gui/screens/GuiMainMenu.h"
#include "client/gui/screens/GuiDownloadTerrain.h"
#include "client/gui/screens/GuiIngame.h"
#include "client/gui/screens/GuiSavingLevelString.h"
#include "client/gui/screens/GuiWinGame.h"
#include "world/inventory/Container.h"
#include "world/inventory/IInventory.h"
#include "world/inventory/InventoryBasic.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/inventory/Slot.h"
#include "world/item/Item.h"
#include "world/item/ItemMap.h"
#include "world/item/ItemStack.h"
#include "network/NetworkManager.h"
#include "network/packet/Packet0KeepAlive.h"
#include "network/packet/Packet1Login.h"
#include "network/packet/Packet17Sleep.h"
#include "network/packet/Packet18Animation.h"
#include "network/packet/Packet2Handshake.h"
#include "network/packet/Packet20NamedEntitySpawn.h"
#include "network/packet/Packet21PickupSpawn.h"
#include "network/packet/Packet22Collect.h"
#include "network/packet/Packet23VehicleSpawn.h"
#include "network/packet/Packet24MobSpawn.h"
#include "network/packet/Packet25EntityPainting.h"
#include "network/packet/Packet26EntityExpOrb.h"
#include "network/packet/Packet28EntityVelocity.h"
#include "network/packet/Packet29DestroyEntity.h"
#include "network/packet/Packet3Chat.h"
#include "network/packet/Packet30Entity.h"
#include "network/packet/Packet34EntityTeleport.h"
#include "network/packet/Packet38EntityStatus.h"
#include "network/packet/Packet39AttachEntity.h"
#include "network/packet/Packet4UpdateTime.h"
#include "network/packet/Packet40EntityMetadata.h"
#include "network/packet/Packet41EntityEffect.h"
#include "network/packet/Packet42RemoveEntityEffect.h"
#include "network/packet/Packet43Experience.h"
#include "network/packet/Packet5PlayerInventory.h"
#include "network/packet/Packet50PreChunk.h"
#include "network/packet/Packet51MapChunk.h"
#include "network/packet/Packet52MultiBlockChange.h"
#include "network/packet/Packet53BlockChange.h"
#include "network/packet/Packet54PlayNoteBlock.h"
#include "network/packet/Packet6SpawnPosition.h"
#include "network/packet/Packet60Explosion.h"
#include "network/packet/Packet61DoorChange.h"
#include "network/packet/Packet70Bed.h"
#include "network/packet/Packet71Weather.h"
#include "network/packet/Packet8UpdateHealth.h"
#include "network/packet/Packet9Respawn.h"
#include "network/packet/Packet10Flying.h"
#include "network/packet/Packet100OpenWindow.h"
#include "network/packet/Packet101CloseWindow.h"
#include "network/packet/Packet103SetSlot.h"
#include "network/packet/Packet104WindowItems.h"
#include "network/packet/Packet105UpdateProgressbar.h"
#include "network/packet/Packet106Transaction.h"
#include "network/packet/Packet130UpdateSign.h"
#include "network/packet/Packet131MapData.h"
#include "network/packet/Packet200Statistic.h"
#include "network/packet/Packet201PlayerInfo.h"
#include "network/packet/Packet250CustomPayload.h"
#include "network/packet/Packet254ServerPing.h"
#include "network/packet/Packet255KickDisconnect.h"
#include "network/Socket.h"
#include "client/particle/EntityCrit2FX.h"
#include "client/particle/EntityPickupFX.h"
#include "client/particle/EffectRenderer.h"
#include "stats/StatFileWriter.h"
#include "stats/StatList.h"
#include "world/level/block/entity/TileEntity.h"
#include "world/level/block/entity/TileEntityBrewingStand.h"
#include "world/level/block/entity/TileEntityDispenser.h"
#include "world/level/block/entity/TileEntityFurnace.h"
#include "world/level/block/entity/TileEntitySign.h"
#include "util/MathHelper.h"
#include "world/phys/AxisAlignedBB.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/level/EnumWorldType.h"
#include "world/level/Explosion.h"
#include "world/level/World.h"
#include "world/level/WorldClient.h"
#include "world/level/WorldInfo.h"
#include "world/level/WorldSettings.h"
#include "world/level/IChunkProvider.h"
#include "client/map/MapData.h"
#include "world/level/storage/MapStorage.h"
#include "world/level/dimension/WorldProvider.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>

#include "platform/AppPlatform.h"
#include <string>
#include <unordered_set>
#include <vector>


namespace RevisionEngine
{

NetClientHandler::NetClientHandler(client::Minecraft* minecraft, const std::string& s, int i) : disconnected(false), loginReceived(false), serverSpawnKnown(false), serverSpawnX(0), serverSpawnY(0), serverSpawnZ(0), netManager(nullptr), mc(minecraft), worldClient(nullptr), field_1210_g(false), mapStorage(new MapStorage(nullptr)), currentServerMaxPlayers(20), rand()
{
    Socket* socket = new Socket();
    socket->connect(s, static_cast<unsigned short>(i));
    netManager = new NetworkManager(std::unique_ptr<Socket>(socket), "Client", this);
}

NetClientHandler::~NetClientHandler()
{
    delete netManager;
    delete mapStorage;
}

void NetClientHandler::processReadPackets()
{
    if (!disconnected)
    {
        netManager->processReadPackets();
    }
    if (serverSpawnKnown && mc->thePlayer != nullptr && mc->theWorld != nullptr
        && mc->theWorld->getIChunkProvider() != nullptr
        && !mc->theWorld->getIChunkProvider()->chunkExists(serverSpawnX >> 4, serverSpawnZ >> 4))
    {
        mc->thePlayer->setPositionAndRotation(serverSpawnX + 0.5, serverSpawnY + 1.0, serverSpawnZ + 0.5, mc->thePlayer->rotationYaw, mc->thePlayer->rotationPitch);
        mc->thePlayer->motionX = 0.0;
        mc->thePlayer->motionY = 0.0;
        mc->thePlayer->motionZ = 0.0;
        mc->thePlayer->onGround = true;
    }
}

void NetClientHandler::addToSendQueue(Packet* packet)
{
    if (disconnected)
    {
        delete packet;
        return;
    }
    netManager->addToSendQueue(packet);
}

void NetClientHandler::func_28117_a(Packet* packet)
{
    if (disconnected)
    {
        delete packet;
        return;
    }
    netManager->addToSendQueue(packet);
    netManager->serverShutdown();
}

void NetClientHandler::disconnect()
{
    disconnected = true;
    netManager->networkShutdown("disconnect.closed", {});
}

void NetClientHandler::handleLogin(Packet1Login* packet1login)
{
    if (WorldProvider::getProviderForDimension(packet1login->worldType) == nullptr)
    {
        netManager->networkShutdown("disconnect.genericReason", { "Invalid dimension " + std::to_string(packet1login->worldType) });
        return;
    }
    mc->playerController = new PlayerControllerMP(mc, this);
    mc->statFileWriter->readStat(StatList::joinMultiplayerStat, 1);
    worldClient = new WorldClient(this, new WorldSettings(packet1login->mapSeed, packet1login->serverMode, false, false, packet1login->field_46032_d), packet1login->worldType, packet1login->difficultySetting);
    worldClient->multiplayerWorld = true;
    mc->changeWorld1(worldClient);
    mc->thePlayer->dimension = packet1login->worldType;
    mc->displayGuiScreen(new GuiDownloadTerrain(this));
    // The local player keeps id 0 (vanilla convention) so it can never collide
    // with a server-assigned entity id; the protocol version is not an entity id.
    mc->thePlayer->entityId = 0;
    mc->thePlayer->setPlayerNumber(packet1login->playerNumber);
    mc->thePlayer->applySkin();
    currentServerMaxPlayers = packet1login->maxPlayers;
    static_cast<PlayerControllerMP*>(mc->playerController)->setCreative(packet1login->serverMode == 1);
    // Everything after this point may touch worldClient / thePlayer.
    loginReceived = true;
}

void NetClientHandler::handlePickupSpawn(Packet21PickupSpawn* packet21pickupspawn)
{
    double d = static_cast<double>(packet21pickupspawn->xPosition) / 32.0;
    double d1 = static_cast<double>(packet21pickupspawn->yPosition) / 32.0;
    double d2 = static_cast<double>(packet21pickupspawn->zPosition) / 32.0;
    EntityItem* entityitem = new EntityItem(worldClient, d, d1, d2, new ItemStack(packet21pickupspawn->itemID, packet21pickupspawn->count, packet21pickupspawn->itemDamage));
    entityitem->motionX = static_cast<double>(packet21pickupspawn->rotation) / 128.0;
    entityitem->motionY = static_cast<double>(packet21pickupspawn->pitch) / 128.0;
    entityitem->motionZ = static_cast<double>(packet21pickupspawn->roll) / 128.0;
    entityitem->serverPosX = packet21pickupspawn->xPosition;
    entityitem->serverPosY = packet21pickupspawn->yPosition;
    entityitem->serverPosZ = packet21pickupspawn->zPosition;
    worldClient->addEntityToWorld(packet21pickupspawn->entityId, entityitem);
}

void NetClientHandler::handleVehicleSpawn(Packet23VehicleSpawn* packet23vehiclespawn)
{
    double d = static_cast<double>(packet23vehiclespawn->xPosition) / 32.0;
    double d1 = static_cast<double>(packet23vehiclespawn->yPosition) / 32.0;
    double d2 = static_cast<double>(packet23vehiclespawn->zPosition) / 32.0;
    Entity* obj = nullptr;
    if (packet23vehiclespawn->type == 10)
    {
        obj = new EntityMinecart(worldClient, d, d1, d2, 0);
    }
    if (packet23vehiclespawn->type == 11)
    {
        obj = new EntityMinecart(worldClient, d, d1, d2, 1);
    }
    if (packet23vehiclespawn->type == 12)
    {
        obj = new EntityMinecart(worldClient, d, d1, d2, 2);
    }
    if (packet23vehiclespawn->type == 90)
    {
        obj = new EntityFishHook(worldClient, d, d1, d2);
    }
    if (packet23vehiclespawn->type == 60)
    {
        obj = new EntityArrow(worldClient, d, d1, d2);
    }
    if (packet23vehiclespawn->type == 61)
    {
        obj = new EntitySnowball(worldClient, d, d1, d2);
    }
    if (packet23vehiclespawn->type == 65)
    {
        obj = new EntityEnderPearl(worldClient, d, d1, d2);
    }
    if (packet23vehiclespawn->type == 72)
    {
        obj = new EntityEnderEye(worldClient, d, d1, d2);
    }
    if (packet23vehiclespawn->type == 79)
    {
        obj = new EntityDragonFireball(worldClient, d, d1, d2, static_cast<double>(packet23vehiclespawn->speedX) / 8000.0, static_cast<double>(packet23vehiclespawn->speedY) / 8000.0, static_cast<double>(packet23vehiclespawn->speedZ) / 8000.0);
        packet23vehiclespawn->throwerEntityId = 0;
    }
    if (packet23vehiclespawn->type == 63)
    {
        obj = new EntityFireball(worldClient, d, d1, d2, static_cast<double>(packet23vehiclespawn->speedX) / 8000.0, static_cast<double>(packet23vehiclespawn->speedY) / 8000.0, static_cast<double>(packet23vehiclespawn->speedZ) / 8000.0);
        packet23vehiclespawn->throwerEntityId = 0;
    }
    if (packet23vehiclespawn->type == 64)
    {
        obj = new EntitySmallFireball(worldClient, d, d1, d2, static_cast<double>(packet23vehiclespawn->speedX) / 8000.0, static_cast<double>(packet23vehiclespawn->speedY) / 8000.0, static_cast<double>(packet23vehiclespawn->speedZ) / 8000.0);
        packet23vehiclespawn->throwerEntityId = 0;
    }
    if (packet23vehiclespawn->type == 62)
    {
        obj = new EntityEgg(worldClient, d, d1, d2);
    }
    if (packet23vehiclespawn->type == 73)
    {
        obj = new EntityPotion(worldClient, d, d1, d2, packet23vehiclespawn->throwerEntityId);
        packet23vehiclespawn->throwerEntityId = 0;
    }
    if (packet23vehiclespawn->type == 1)
    {
        obj = new EntityBoat(worldClient, d, d1, d2);
    }
    if (packet23vehiclespawn->type == 50)
    {
        obj = new EntityTNTPrimed(worldClient, d, d1, d2);
    }
    if (packet23vehiclespawn->type == 51)
    {
        obj = new EntityEnderCrystal(worldClient, d, d1, d2);
    }
    if (packet23vehiclespawn->type == 70)
    {
        // Java 1.5.2 NetClientHandler.java:269: the block id and metadata of
        // falling sand travel in the thrower/data field, not in the type.
        obj = new EntityFallingSand(worldClient, d, d1, d2, packet23vehiclespawn->throwerEntityId & 65535, packet23vehiclespawn->throwerEntityId >> 16);
        packet23vehiclespawn->throwerEntityId = 0;
    }
    if (packet23vehiclespawn->type == 71)
    {
        // Java 1.5.2 NetClientHandler.java:207. The thrower field carries the
        // hanging direction.
        obj = new EntityItemFrame(worldClient, static_cast<int>(d), static_cast<int>(d1), static_cast<int>(d2), packet23vehiclespawn->throwerEntityId);
        packet23vehiclespawn->throwerEntityId = 0;
    }
    if (obj != nullptr)
    {
        obj->serverPosX = packet23vehiclespawn->xPosition;
        obj->serverPosY = packet23vehiclespawn->yPosition;
        obj->serverPosZ = packet23vehiclespawn->zPosition;
        obj->rotationYaw = 0.0f;
        obj->rotationPitch = 0.0f;
        Entity** aentity = obj->getParts();
        if (aentity != nullptr)
        {
            int i = packet23vehiclespawn->entityId - obj->entityId;
            for (int j = 0; aentity[j] != nullptr; j++)
            {
                aentity[j]->entityId += i;
            }
        }
        obj->entityId = packet23vehiclespawn->entityId;
        worldClient->addEntityToWorld(packet23vehiclespawn->entityId, obj);
        if (packet23vehiclespawn->throwerEntityId > 0)
        {
            if (packet23vehiclespawn->type == 60)
            {
                Entity* entity = getEntityByID(packet23vehiclespawn->throwerEntityId);
                EntityLiving* entityliving = dynamic_cast<EntityLiving*>(entity);
                if (entityliving != nullptr)
                {
                    static_cast<EntityArrow*>(obj)->shootingEntity = entityliving;
                }
            }
            obj->setVelocity(static_cast<double>(packet23vehiclespawn->speedX) / 8000.0, static_cast<double>(packet23vehiclespawn->speedY) / 8000.0, static_cast<double>(packet23vehiclespawn->speedZ) / 8000.0);
        }
    }
}

void NetClientHandler::handleEntityExpOrb(Packet26EntityExpOrb* packet26entityexporb)
{
    EntityXPOrb* entityxporb = new EntityXPOrb(worldClient, packet26entityexporb->posX, packet26entityexporb->posY, packet26entityexporb->posZ, packet26entityexporb->count);
    entityxporb->serverPosX = packet26entityexporb->posX;
    entityxporb->serverPosY = packet26entityexporb->posY;
    entityxporb->serverPosZ = packet26entityexporb->posZ;
    entityxporb->rotationYaw = 0.0f;
    entityxporb->rotationPitch = 0.0f;
    entityxporb->entityId = packet26entityexporb->entityId;
    worldClient->addEntityToWorld(packet26entityexporb->entityId, entityxporb);
}

void NetClientHandler::handleWeather(Packet71Weather* packet71weather)
{
    double d = static_cast<double>(packet71weather->posX) / 32.0;
    double d1 = static_cast<double>(packet71weather->posY) / 32.0;
    double d2 = static_cast<double>(packet71weather->posZ) / 32.0;
    EntityLightningBolt* entitylightningbolt = nullptr;
    if (packet71weather->isLightningBolt == 1)
    {
        entitylightningbolt = new EntityLightningBolt(worldClient, d, d1, d2);
    }
    if (entitylightningbolt != nullptr)
    {
        entitylightningbolt->serverPosX = packet71weather->posX;
        entitylightningbolt->serverPosY = packet71weather->posY;
        entitylightningbolt->serverPosZ = packet71weather->posZ;
        entitylightningbolt->rotationYaw = 0.0f;
        entitylightningbolt->rotationPitch = 0.0f;
        entitylightningbolt->entityId = packet71weather->entityID;
        worldClient->addWeatherEffect(entitylightningbolt);
    }
}

void NetClientHandler::handleEntityPainting(Packet25EntityPainting* packet25entitypainting)
{
    EntityPainting* entitypainting = new EntityPainting(worldClient, packet25entitypainting->xPosition, packet25entitypainting->yPosition, packet25entitypainting->zPosition, packet25entitypainting->direction, packet25entitypainting->title);
    worldClient->addEntityToWorld(packet25entitypainting->entityId, entitypainting);
}

void NetClientHandler::handleEntityVelocity(Packet28EntityVelocity* packet28entityvelocity)
{
    Entity* entity = getEntityByID(packet28entityvelocity->entityId);
    if (entity == nullptr)
    {
        return;
    }
    entity->setVelocity(static_cast<double>(packet28entityvelocity->motionX) / 8000.0, static_cast<double>(packet28entityvelocity->motionY) / 8000.0, static_cast<double>(packet28entityvelocity->motionZ) / 8000.0);
}

void NetClientHandler::handleEntityMetadata(Packet40EntityMetadata* packet40entitymetadata)
{
    Entity* entity = getEntityByID(packet40entitymetadata->entityId);
    if (entity != nullptr)
    {
        entity->getDataWatcher()->updateWatchedObjectsFromList(packet40entitymetadata->getMetadata());
    }
}

void NetClientHandler::handleNamedEntitySpawn(Packet20NamedEntitySpawn* packet20namedentityspawn)
{
    double d = static_cast<double>(packet20namedentityspawn->xPosition) / 32.0;
    double d1 = static_cast<double>(packet20namedentityspawn->yPosition) / 32.0;
    double d2 = static_cast<double>(packet20namedentityspawn->zPosition) / 32.0;
    float f = static_cast<float>(packet20namedentityspawn->rotation * 360) / 256.0f;
    float f1 = static_cast<float>(packet20namedentityspawn->pitch * 360) / 256.0f;
    EntityOtherPlayerMP* entityotherplayermp = new EntityOtherPlayerMP(mc->theWorld, packet20namedentityspawn->name);
    entityotherplayermp->setPlayerNumber(packet20namedentityspawn->playerNumber);
    entityotherplayermp->setNetworkSkin(packet20namedentityspawn->skinId);
    entityotherplayermp->prevPosX = entityotherplayermp->lastTickPosX = entityotherplayermp->serverPosX = packet20namedentityspawn->xPosition;
    entityotherplayermp->prevPosY = entityotherplayermp->lastTickPosY = entityotherplayermp->serverPosY = packet20namedentityspawn->yPosition;
    entityotherplayermp->prevPosZ = entityotherplayermp->lastTickPosZ = entityotherplayermp->serverPosZ = packet20namedentityspawn->zPosition;
    int i = packet20namedentityspawn->currentItem;
    if (i == 0)
    {
        entityotherplayermp->inventory->mainInventory[entityotherplayermp->inventory->currentItem] = nullptr;
    }
    else
    {
        entityotherplayermp->inventory->mainInventory[entityotherplayermp->inventory->currentItem] = new ItemStack(i, 1, 0);
    }
    entityotherplayermp->setPositionAndRotation(d, d1, d2, f, f1);
    worldClient->addEntityToWorld(packet20namedentityspawn->entityId, entityotherplayermp);
}

void NetClientHandler::handleEntityTeleport(Packet34EntityTeleport* packet34entityteleport)
{
    Entity* entity = getEntityByID(packet34entityteleport->entityId);
    if (entity == nullptr)
    {
        return;
    }
    entity->serverPosX = packet34entityteleport->xPosition;
    entity->serverPosY = packet34entityteleport->yPosition;
    entity->serverPosZ = packet34entityteleport->zPosition;
    double d = static_cast<double>(entity->serverPosX) / 32.0;
    double d1 = static_cast<double>(entity->serverPosY) / 32.0 + 0.015625;
    double d2 = static_cast<double>(entity->serverPosZ) / 32.0;
    float f = static_cast<float>(packet34entityteleport->yaw * 360) / 256.0f;
    float f1 = static_cast<float>(packet34entityteleport->pitch * 360) / 256.0f;
    entity->setPositionAndRotation2(d, d1, d2, f, f1, 3);
}

void NetClientHandler::handleEntity(Packet30Entity* packet30entity)
{
    Entity* entity = getEntityByID(packet30entity->entityId);
    if (entity == nullptr)
    {
        return;
    }
    entity->serverPosX += packet30entity->xPosition;
    entity->serverPosY += packet30entity->yPosition;
    entity->serverPosZ += packet30entity->zPosition;
    double d = static_cast<double>(entity->serverPosX) / 32.0;
    double d1 = static_cast<double>(entity->serverPosY) / 32.0;
    double d2 = static_cast<double>(entity->serverPosZ) / 32.0;
    float f = packet30entity->rotating ? static_cast<float>(packet30entity->yaw * 360) / 256.0f : entity->rotationYaw;
    float f1 = packet30entity->rotating ? static_cast<float>(packet30entity->pitch * 360) / 256.0f : entity->rotationPitch;
    entity->setPositionAndRotation2(d, d1, d2, f, f1, 3);
}

void NetClientHandler::handleDestroyEntity(Packet29DestroyEntity* packet29destroyentity)
{
    worldClient->removeEntityFromWorld(packet29destroyentity->entityId);
}

void NetClientHandler::handleFlying(Packet10Flying* packet10flying)
{
    EntityPlayerSP* entityplayersp = static_cast<EntityPlayerSP*>(mc->thePlayer);
    double d = entityplayersp->posX;
    double d1 = entityplayersp->posY;
    double d2 = entityplayersp->posZ;
    float f = entityplayersp->rotationYaw;
    float f1 = entityplayersp->rotationPitch;
    if (packet10flying->moving)
    {
        d = packet10flying->xPosition;
        d1 = packet10flying->yPosition;
        d2 = packet10flying->zPosition;
    }
    if (packet10flying->rotating)
    {
        f = packet10flying->yaw;
        f1 = packet10flying->pitch;
    }
    entityplayersp->ySize = 0.0f;
    entityplayersp->motionX = entityplayersp->motionY = entityplayersp->motionZ = 0.0;
    entityplayersp->setPositionAndRotation(d, d1, d2, f, f1);
    Packet10Flying* packet10flying1 = new Packet10Flying(true);
    packet10flying1->moving = true;
    packet10flying1->rotating = true;
    packet10flying1->onGround = packet10flying->onGround;
    packet10flying1->xPosition = mc->thePlayer->posX;
    packet10flying1->yPosition = mc->thePlayer->boundingBox->minY;
    packet10flying1->zPosition = mc->thePlayer->posZ;
    packet10flying1->stance = mc->thePlayer->posY;
    packet10flying1->yaw = mc->thePlayer->rotationYaw;
    packet10flying1->pitch = mc->thePlayer->rotationPitch;
    addToSendQueue(packet10flying1);
    if (!field_1210_g)
    {
        mc->thePlayer->prevPosX = mc->thePlayer->posX;
        mc->thePlayer->prevPosY = mc->thePlayer->posY;
        mc->thePlayer->prevPosZ = mc->thePlayer->posZ;
        field_1210_g = true;
        mc->displayGuiScreen(nullptr);
    }
}

void NetClientHandler::handlePreChunk(Packet50PreChunk* packet50prechunk)
{
    worldClient->doPreChunk(packet50prechunk->xPosition, packet50prechunk->yPosition, packet50prechunk->mode);
}

void NetClientHandler::handleMultiBlockChange(Packet52MultiBlockChange* packet52multiblockchange)
{
    Chunk* chunk = worldClient->getChunkFromChunkCoords(packet52multiblockchange->xPosition, packet52multiblockchange->zPosition);
    if (chunk == nullptr)
    {
        return;
    }
    int i = packet52multiblockchange->xPosition * 16;
    int j = packet52multiblockchange->zPosition * 16;
    for (int k = 0; k < packet52multiblockchange->size; k++)
    {
        std::int16_t word0 = packet52multiblockchange->coordinateArray[k];
        int l = packet52multiblockchange->typeArray[k] & 0xff;
        std::int8_t byte0 = static_cast<std::int8_t>(packet52multiblockchange->metadataArray[k]);
        int i1 = word0 >> 12 & 0xf;
        int j1 = word0 >> 8 & 0xf;
        int k1 = word0 & 0xff;
        chunk->setBlockIDWithMetadata(i1, k1, j1, l, byte0);
        worldClient->invalidateBlockReceiveRegion(i1 + i, k1, j1 + j, i1 + i, k1, j1 + j);
        worldClient->markBlocksDirty(i1 + i, k1, j1 + j, i1 + i, k1, j1 + j);
    }
}

void NetClientHandler::handleMapChunk(Packet51MapChunk* packet51mapchunk)
{
    worldClient->invalidateBlockReceiveRegion(packet51mapchunk->xPosition, packet51mapchunk->yPosition, packet51mapchunk->zPosition, (packet51mapchunk->xPosition + packet51mapchunk->xSize) - 1, (packet51mapchunk->yPosition + packet51mapchunk->ySize) - 1, (packet51mapchunk->zPosition + packet51mapchunk->zSize) - 1);
    worldClient->setChunkData(packet51mapchunk->xPosition, packet51mapchunk->yPosition, packet51mapchunk->zPosition, packet51mapchunk->xSize, packet51mapchunk->ySize, packet51mapchunk->zSize, packet51mapchunk->chunk.data());
    if (!packet51mapchunk->biomes.empty())
    {
        worldClient->setBiomeIds(packet51mapchunk->xPosition >> 4, packet51mapchunk->zPosition >> 4, packet51mapchunk->biomes.data(), static_cast<int>(packet51mapchunk->biomes.size()));
    }
}

void NetClientHandler::handleBlockChange(Packet53BlockChange* packet53blockchange)
{
    worldClient->setBlockAndMetadataAndInvalidate(packet53blockchange->xPosition, packet53blockchange->yPosition, packet53blockchange->zPosition, packet53blockchange->type, packet53blockchange->metadata);
}

void NetClientHandler::handleKickDisconnect(Packet255KickDisconnect* packet255kickdisconnect)
{
    netManager->networkShutdown("disconnect.kicked", {});
    disconnected = true;
    mc->requestClientDisconnect("disconnect.disconnected", "disconnect.genericReason", { packet255kickdisconnect->reason });
}

void NetClientHandler::handleErrorMessage(const std::string& s, const std::vector<std::string>& arguments)
{
    (void)arguments;
    if (disconnected)
    {
        return;
    }
    disconnected = true;
    // Deferred like handleKickDisconnect — this handler is usually reached
    // from WorldClient::tick() or a GUI updateScreen() stack.
    mc->requestClientDisconnect("disconnect.lost", s, arguments);
}

void NetClientHandler::handleCollect(Packet22Collect* packet22collect)
{
    Entity* entity = getEntityByID(packet22collect->collectedEntityId);
    Entity* obj = getEntityByID(packet22collect->collectorEntityId);
    if (obj == nullptr)
    {
        obj = mc->thePlayer;
    }
    if (entity != nullptr)
    {
        worldClient->playSoundAtEntity(entity, "random.pop", 0.2f, ((rand.nextFloat() - rand.nextFloat()) * 0.7f + 1.0f) * 2.0f);
        mc->effectRenderer->addEffect(new EntityPickupFX(mc->theWorld, entity, obj, -0.5f));
        worldClient->removeEntityFromWorld(packet22collect->collectedEntityId);
    }
}

void NetClientHandler::handleChat(Packet3Chat* packet3chat)
{
    mc->ingameGUI->addChatMessage(packet3chat->message);
}

void NetClientHandler::handleArmAnimation(Packet18Animation* packet18animation)
{
    Entity* entity = getEntityByID(packet18animation->entityId);
    if (entity == nullptr)
    {
        return;
    }
    EntityPlayer* entityplayer = dynamic_cast<EntityPlayer*>(entity);
    if (packet18animation->animate == 1)
    {
        if (entityplayer != nullptr)
        {
            entityplayer->swingItem();
        }
    }
    else if (packet18animation->animate == 2)
    {
        entity->performHurtAnimation();
    }
    else if (packet18animation->animate == 3)
    {
        if (entityplayer != nullptr)
        {
            entityplayer->wakeUpPlayer(false, false, false);
        }
    }
    else if (packet18animation->animate == 4)
    {
        if (entityplayer != nullptr)
        {
            entityplayer->func_6420_o();
        }
    }
    else if (packet18animation->animate == 6)
    {
        mc->effectRenderer->addEffect(new EntityCrit2FX(mc->theWorld, entity));
    }
    else if (packet18animation->animate == 7)
    {
        mc->effectRenderer->addEffect(new EntityCrit2FX(mc->theWorld, entity, "magicCrit"));
    }
}

void NetClientHandler::handleSleep(Packet17Sleep* packet17sleep)
{
    Entity* entity = getEntityByID(packet17sleep->entityID);
    if (entity == nullptr)
    {
        return;
    }
    EntityPlayer* entityplayer = dynamic_cast<EntityPlayer*>(entity);
    if (packet17sleep->field_22046_e == 0 && entityplayer != nullptr)
    {
        entityplayer->sleepInBedAt(packet17sleep->bedX, packet17sleep->bedY, packet17sleep->bedZ);
    }
}

void NetClientHandler::handleHandshake(Packet2Handshake* packet2handshake)
{
    // Revision11 does no account or user verification. A Java client answers
    // the server key by asking session.minecraft.net to confirm the player
    // ("hasJoined"); we never contact a session service and simply log in
    // with the configured username, so the server key is irrelevant here.
    //
    // The consequence is deliberate: any server that requires that check -
    // which includes every original Java 1.1 server - cannot be joined with
    // this client, because we cannot produce a valid hasJoined result. LAN
    // worlds and other Revision11 builds send "-" and take the claimed
    // username at face value, so they still work.
    (void)packet2handshake;
    REV11_LOG_DEBUG("[cli] got handshake, sending login as '%s'\n", mc->session->username.c_str());
    Packet1Login* login = new Packet1Login(mc->session->username, 23);
    if (mc->gameSettings != nullptr)
    {
        login->playerSkin = static_cast<std::int8_t>(mc->gameSettings->playerSkin);
    }
    addToSendQueue(login);
}

void NetClientHandler::handleMobSpawn(Packet24MobSpawn* packet24mobspawn)
{
    double d = static_cast<double>(packet24mobspawn->xPosition) / 32.0;
    double d1 = static_cast<double>(packet24mobspawn->yPosition) / 32.0;
    double d2 = static_cast<double>(packet24mobspawn->zPosition) / 32.0;
    float f = static_cast<float>(packet24mobspawn->yaw * 360) / 256.0f;
    float f1 = static_cast<float>(packet24mobspawn->pitch * 360) / 256.0f;
    EntityLiving* entityliving = dynamic_cast<EntityLiving*>(EntityList::createEntity(packet24mobspawn->type, mc->theWorld));
    if (entityliving == nullptr)
    {
        return;
    }
    entityliving->serverPosX = packet24mobspawn->xPosition;
    entityliving->serverPosY = packet24mobspawn->yPosition;
    entityliving->serverPosZ = packet24mobspawn->zPosition;
    Entity** aentity = entityliving->getParts();
    if (aentity != nullptr)
    {
        int i = packet24mobspawn->entityId - entityliving->entityId;
        for (int j = 0; aentity[j] != nullptr; j++)
        {
            aentity[j]->entityId += i;
        }
    }
    entityliving->entityId = packet24mobspawn->entityId;
    entityliving->setPositionAndRotation(d, d1, d2, f, f1);
    worldClient->addEntityToWorld(packet24mobspawn->entityId, entityliving);
    entityliving->getDataWatcher()->updateWatchedObjectsFromList(packet24mobspawn->getMetadata());
}

void NetClientHandler::handleUpdateTime(Packet4UpdateTime* packet4updatetime)
{
    mc->theWorld->setWorldTime(packet4updatetime->time);
}

void NetClientHandler::handleSpawnPosition(Packet6SpawnPosition* packet6spawnposition)
{
    serverSpawnX = packet6spawnposition->xPosition;
    serverSpawnY = packet6spawnposition->yPosition;
    serverSpawnZ = packet6spawnposition->zPosition;
    serverSpawnKnown = true;
    if (mc->thePlayer == nullptr)
    {
        return;
    }
    mc->thePlayer->setPlayerSpawnCoordinate(new ChunkCoordinates(serverSpawnX, serverSpawnY, serverSpawnZ));
    mc->theWorld->getWorldInfo()->setSpawn(serverSpawnX, serverSpawnY, serverSpawnZ);
    mc->thePlayer->setPositionAndRotation(serverSpawnX + 0.5, serverSpawnY + 1.0, serverSpawnZ + 0.5, mc->thePlayer->rotationYaw, mc->thePlayer->rotationPitch);
    mc->thePlayer->motionX = 0.0;
    mc->thePlayer->motionY = 0.0;
    mc->thePlayer->motionZ = 0.0;
}

void NetClientHandler::handleAttachEntity(Packet39AttachEntity* packet39attachentity)
{
    Entity* obj = getEntityByID(packet39attachentity->entityId);
    Entity* entity = getEntityByID(packet39attachentity->vehicleEntityId);
    if (packet39attachentity->entityId == mc->thePlayer->entityId)
    {
        obj = mc->thePlayer;
    }
    if (obj == nullptr)
    {
        return;
    }
    obj->mountEntity(entity);
}

void NetClientHandler::handleEntityStatus(Packet38EntityStatus* packet38entitystatus)
{
    Entity* entity = getEntityByID(packet38entitystatus->entityId);
    if (entity != nullptr)
    {
        entity->handleHealthUpdate(packet38entitystatus->entityStatus);
    }
}

Entity* NetClientHandler::getEntityByID(int i)
{
    if (i == mc->thePlayer->entityId)
    {
        return mc->thePlayer;
    }
    return worldClient->getEntityByID(i);
}

void NetClientHandler::handleHealth(Packet8UpdateHealth* packet8updatehealth)
{
    mc->thePlayer->setHealth(packet8updatehealth->healthMP);
    mc->thePlayer->getFoodStats()->setFoodLevel(packet8updatehealth->food);
    mc->thePlayer->getFoodStats()->setFoodSaturationLevel(packet8updatehealth->foodSaturation);
}

void NetClientHandler::handleExperience(Packet43Experience* packet43experience)
{
    mc->thePlayer->setXPStats(packet43experience->experience, packet43experience->experienceTotal, packet43experience->experienceLevel);
}

void NetClientHandler::handleRespawn(Packet9Respawn* packet9respawn)
{
    // Same server-controlled dimension as S01: an unknown value would make
    // WorldProvider::getProviderForDimension return null and the World constructor would dereference it.
    if (WorldProvider::getProviderForDimension(packet9respawn->respawnDimension) == nullptr)
    {
        netManager->networkShutdown("disconnect.genericReason", { "Invalid dimension " + std::to_string(packet9respawn->respawnDimension) });
        return;
    }
    if (packet9respawn->respawnDimension != mc->thePlayer->dimension || packet9respawn->mapSeed != mc->thePlayer->worldObj->getWorldSeed())
    {
        field_1210_g = false;
        worldClient = new WorldClient(this, new WorldSettings(packet9respawn->mapSeed, packet9respawn->creativeMode, false, false, packet9respawn->field_46031_f), packet9respawn->respawnDimension, packet9respawn->difficulty);
        worldClient->multiplayerWorld = true;
        mc->changeWorld1(worldClient);
        mc->thePlayer->dimension = packet9respawn->respawnDimension;
        mc->displayGuiScreen(new GuiDownloadTerrain(this));
    }
    mc->respawn(true, packet9respawn->respawnDimension, false);
    static_cast<PlayerControllerMP*>(mc->playerController)->setCreative(packet9respawn->creativeMode == 1);
}

void NetClientHandler::handleExplosion(Packet60Explosion* packet60explosion)
{
    Explosion* explosion = new Explosion(mc->theWorld, nullptr, packet60explosion->explosionX, packet60explosion->explosionY, packet60explosion->explosionZ, packet60explosion->explosionSize);
    for (const std::array<int, 3>& pos : packet60explosion->destroyedBlockPositions)
    {
        explosion->destroyedBlockPositions.insert(ChunkPosition(pos[0], pos[1], pos[2]));
    }
    explosion->doExplosionB(true);
    delete explosion;
}

void NetClientHandler::handleOpenWindow(Packet100OpenWindow* packet100openwindow)
{
    if (packet100openwindow->inventoryType == 0)
    {
        InventoryBasic* inventorybasic = new InventoryBasic(packet100openwindow->windowTitle, packet100openwindow->slotsCount);
        mc->thePlayer->displayGUIChest(inventorybasic);
        mc->thePlayer->craftingInventory->windowId = packet100openwindow->windowId;
    }
    else if (packet100openwindow->inventoryType == 2)
    {
        TileEntityFurnace* tileentityfurnace = new TileEntityFurnace();
        mc->thePlayer->displayGUIFurnace(tileentityfurnace);
        mc->thePlayer->craftingInventory->windowId = packet100openwindow->windowId;
    }
    else if (packet100openwindow->inventoryType == 5)
    {
        TileEntityBrewingStand* tileentitybrewingstand = new TileEntityBrewingStand();
        mc->thePlayer->displayGUIBrewingStand(tileentitybrewingstand);
        mc->thePlayer->craftingInventory->windowId = packet100openwindow->windowId;
    }
    else if (packet100openwindow->inventoryType == 3)
    {
        TileEntityDispenser* tileentitydispenser = new TileEntityDispenser();
        mc->thePlayer->displayGUIDispenser(tileentitydispenser);
        mc->thePlayer->craftingInventory->windowId = packet100openwindow->windowId;
    }
    else if (packet100openwindow->inventoryType == 1)
    {
        mc->thePlayer->displayWorkbenchGUI(util::MathHelper::floor_double(mc->thePlayer->posX), util::MathHelper::floor_double(mc->thePlayer->posY), util::MathHelper::floor_double(mc->thePlayer->posZ));
        mc->thePlayer->craftingInventory->windowId = packet100openwindow->windowId;
    }
    else if (packet100openwindow->inventoryType == 4)
    {
        mc->thePlayer->displayGUIEnchantment(util::MathHelper::floor_double(mc->thePlayer->posX), util::MathHelper::floor_double(mc->thePlayer->posY), util::MathHelper::floor_double(mc->thePlayer->posZ));
        mc->thePlayer->craftingInventory->windowId = packet100openwindow->windowId;
    }
}

void NetClientHandler::handleSetSlot(Packet103SetSlot* packet103setslot)
{
    if (packet103setslot->windowId == -1)
    {
        mc->thePlayer->inventory->setItemStack(packet103setslot->myItemStack);
    }
    else if (packet103setslot->windowId == 0 && packet103setslot->itemSlot >= 36 && packet103setslot->itemSlot < 45)
    {
        Slot* slot = mc->thePlayer->inventorySlots->getSlot(packet103setslot->itemSlot);
        if (slot == nullptr)
        {
            return;
        }
        ItemStack* itemstack = slot->getStack();
        if (packet103setslot->myItemStack != nullptr && (itemstack == nullptr || itemstack->stackSize < packet103setslot->myItemStack->stackSize))
        {
            packet103setslot->myItemStack->animationsToGo = 5;
        }
        mc->thePlayer->inventorySlots->putStackInSlot(packet103setslot->itemSlot, packet103setslot->myItemStack);
    }
    else if (packet103setslot->windowId == mc->thePlayer->craftingInventory->windowId)
    {
        mc->thePlayer->craftingInventory->putStackInSlot(packet103setslot->itemSlot, packet103setslot->myItemStack);
    }
}

void NetClientHandler::handleContainerTransaction(Packet106Transaction* packet106transaction)
{
    Container* container = nullptr;
    if (packet106transaction->windowId == 0)
    {
        container = mc->thePlayer->inventorySlots;
    }
    else if (packet106transaction->windowId == mc->thePlayer->craftingInventory->windowId)
    {
        container = mc->thePlayer->craftingInventory;
    }
    if (container != nullptr)
    {
        if (packet106transaction->accepted)
        {
            container->func_20113_a(packet106transaction->shortWindowId);
        }
        else
        {
            container->func_20110_b(packet106transaction->shortWindowId);
            addToSendQueue(new Packet106Transaction(packet106transaction->windowId, packet106transaction->shortWindowId, true));
        }
    }
}

void NetClientHandler::handleWindowItems(Packet104WindowItems* packet104windowitems)
{
    if (packet104windowitems->windowId == 0)
    {
        mc->thePlayer->inventorySlots->putStacksInSlots(packet104windowitems->itemStack);
    }
    else if (packet104windowitems->windowId == mc->thePlayer->craftingInventory->windowId)
    {
        mc->thePlayer->craftingInventory->putStacksInSlots(packet104windowitems->itemStack);
    }
}

void NetClientHandler::handleUpdateSign(Packet130UpdateSign* packet130updatesign)
{
    if (mc->theWorld->blockExists(packet130updatesign->xPosition, packet130updatesign->yPosition, packet130updatesign->zPosition))
    {
        TileEntity* tileentity = mc->theWorld->getBlockTileEntity(packet130updatesign->xPosition, packet130updatesign->yPosition, packet130updatesign->zPosition);
        TileEntitySign* tileentitysign = dynamic_cast<TileEntitySign*>(tileentity);
        if (tileentitysign != nullptr)
        {
            for (int i = 0; i < 4; i++)
            {
                tileentitysign->signText[i] = packet130updatesign->signLines[i];
            }
            tileentitysign->onInventoryChanged();
        }
    }
}

void NetClientHandler::handleUpdateProgressbar(Packet105UpdateProgressbar* packet105updateprogressbar)
{
    registerPacket(packet105updateprogressbar);
    if (mc->thePlayer->craftingInventory != nullptr && mc->thePlayer->craftingInventory->windowId == packet105updateprogressbar->windowId)
    {
        mc->thePlayer->craftingInventory->updateProgressBar(packet105updateprogressbar->progressBar, packet105updateprogressbar->progressBarValue);
    }
}

void NetClientHandler::handlePlayerInventory(Packet5PlayerInventory* packet5playerinventory)
{
    Entity* entity = getEntityByID(packet5playerinventory->entityID);
    if (entity != nullptr)
    {
        entity->outfitWithItem(packet5playerinventory->slot, packet5playerinventory->itemID, packet5playerinventory->itemDamage);
    }
}

void NetClientHandler::handleCloseWindow(Packet101CloseWindow* packet101closewindow)
{
    (void)packet101closewindow;
    mc->thePlayer->closeScreen();
}

void NetClientHandler::handleNotePlay(Packet54PlayNoteBlock* packet54playnoteblock)
{
    mc->theWorld->playNoteAt(packet54playnoteblock->xLocation, packet54playnoteblock->yLocation, packet54playnoteblock->zLocation, packet54playnoteblock->instrumentType, packet54playnoteblock->pitch);
}

void NetClientHandler::handleBed(Packet70Bed* packet70bed)
{
    int i = packet70bed->bedState;
    if (i >= 0 && i < 4 && Packet70Bed::bedChat[i] != nullptr)
    {
        mc->thePlayer->addChatMessage(Packet70Bed::bedChat[i]);
    }
    if (i == 1)
    {
        worldClient->getWorldInfo()->setIsRaining(true);
        worldClient->setRainStrength(1.0F);
    }
    else if (i == 2)
    {
        worldClient->getWorldInfo()->setIsRaining(false);
        worldClient->setRainStrength(0.0F);
    }
    else if (i == 3)
    {
        static_cast<PlayerControllerMP*>(mc->playerController)->setCreative(packet70bed->gameMode == 1);
    }
    else if (i == 4)
    {
        mc->displayGuiScreen(new GuiWinGame());
    }
}

void NetClientHandler::handleItemData(Packet131MapData* packet131mapdata)
{
    if (packet131mapdata->itemID == Item::map->shiftedIndex)
    {
        MapData* mapdata = ItemMap::getMPMapData(packet131mapdata->uniqueID, mc->theWorld);
        mapdata->func_28171_a(reinterpret_cast<std::int8_t*>(packet131mapdata->itemData.data()), packet131mapdata->itemData.size());
    }
    else
    {
        (void)0;
    }
}

void NetClientHandler::handleDoorChange(Packet61DoorChange* packet61doorchange)
{
    mc->theWorld->playAuxSFX(packet61doorchange->sfxID, packet61doorchange->posX, packet61doorchange->posY, packet61doorchange->posZ, packet61doorchange->auxData);
}

void NetClientHandler::handleStatistic(Packet200Statistic* packet200statistic)
{
    static_cast<EntityClientPlayerMP*>(mc->thePlayer)->incrementStat(StatList::getOneShotStat(packet200statistic->statisticId), packet200statistic->amount);
}

void NetClientHandler::handleEntityEffect(Packet41EntityEffect* packet41entityeffect)
{
    Entity* entity = getEntityByID(packet41entityeffect->entityId);
    EntityLiving* entityliving = dynamic_cast<EntityLiving*>(entity);
    if (entityliving == nullptr)
    {
        return;
    }
    entityliving->addPotionEffect(new PotionEffect(packet41entityeffect->effectId, packet41entityeffect->duration, packet41entityeffect->effectAmp));
}

void NetClientHandler::handleRemoveEntityEffect(Packet42RemoveEntityEffect* packet42removeentityeffect)
{
    Entity* entity = getEntityByID(packet42removeentityeffect->entityId);
    EntityLiving* entityliving = dynamic_cast<EntityLiving*>(entity);
    if (entityliving == nullptr)
    {
        return;
    }
    entityliving->removePotionEffect(packet42removeentityeffect->effectId);
}

bool NetClientHandler::isServerHandler()
{
    return false;
}

bool NetClientHandler::canProcessPacket(Packet* packet) const
{
    if (packet == nullptr)
    {
        return false;
    }
    if (loginReceived)
    {
        return true;
    }
    const int id = packet->getPacketId();
    return id == 1 || id == 2 || id == 255;
}

void NetClientHandler::handlePlayerInfo(Packet201PlayerInfo* packet201playerinfo)
{
    auto it = playerInfoMap.find(packet201playerinfo->playerName);
    GuiSavingLevelString* guisavinglevelstring = it == playerInfoMap.end() ? nullptr : it->second;
    if (guisavinglevelstring == nullptr && packet201playerinfo->isConnected)
    {
        guisavinglevelstring = new GuiSavingLevelString(packet201playerinfo->playerName);
        playerInfoMap[packet201playerinfo->playerName] = guisavinglevelstring;
        playerNames.push_back(guisavinglevelstring);
    }
    if (guisavinglevelstring != nullptr && !packet201playerinfo->isConnected)
    {
        playerInfoMap.erase(packet201playerinfo->playerName);
        playerNames.erase(std::remove(playerNames.begin(), playerNames.end(), guisavinglevelstring), playerNames.end());
    }
    if (packet201playerinfo->isConnected && guisavinglevelstring != nullptr)
    {
        guisavinglevelstring->responseTime = packet201playerinfo->ping;
    }
}

void NetClientHandler::handleKeepAlive(Packet0KeepAlive* packet0keepalive)
{
    addToSendQueue(new Packet0KeepAlive(packet0keepalive->randomId));
}

void NetClientHandler::handleServerPing(Packet254ServerPing* packet254serverping)
{
    registerPacket(packet254serverping);
}

void NetClientHandler::func_44028_a(Packet250CustomPayload* packet250custompayload)
{
    (void)packet250custompayload;
}

} // namespace RevisionEngine