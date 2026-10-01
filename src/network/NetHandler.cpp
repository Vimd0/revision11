#include "network/NetHandler.h"

namespace RevisionEngine
{

bool NetHandler::canProcessPacket(Packet* packet) const
{
    (void)packet;
    return true;
}

void NetHandler::handleMapChunk(Packet51MapChunk*)
{
}

void NetHandler::registerPacket(Packet*)
{
}

void NetHandler::handleErrorMessage(const std::string& s, const std::vector<std::string>& arguments)
{
    (void)s;
    (void)arguments;
}

void NetHandler::handleKickDisconnect(Packet255KickDisconnect*)
{
}

void NetHandler::handleLogin(Packet1Login*)
{
}

void NetHandler::handleFlying(Packet10Flying*)
{
}

void NetHandler::handleMultiBlockChange(Packet52MultiBlockChange*)
{
}

void NetHandler::handleBlockDig(Packet14BlockDig*)
{
}

void NetHandler::handleBlockChange(Packet53BlockChange*)
{
}

void NetHandler::handlePreChunk(Packet50PreChunk*)
{
}

void NetHandler::handleNamedEntitySpawn(Packet20NamedEntitySpawn*)
{
}

void NetHandler::handleEntity(Packet30Entity*)
{
}

void NetHandler::handleEntityTeleport(Packet34EntityTeleport*)
{
}

void NetHandler::handlePlace(Packet15Place*)
{
}

void NetHandler::handleBlockItemSwitch(Packet16BlockItemSwitch*)
{
}

void NetHandler::handleDestroyEntity(Packet29DestroyEntity*)
{
}

void NetHandler::handlePickupSpawn(Packet21PickupSpawn*)
{
}

void NetHandler::handleCollect(Packet22Collect*)
{
}

void NetHandler::handleChat(Packet3Chat*)
{
}

void NetHandler::handleVehicleSpawn(Packet23VehicleSpawn*)
{
}

void NetHandler::handleArmAnimation(Packet18Animation*)
{
}

void NetHandler::handleEntityAction(Packet19EntityAction*)
{
}

void NetHandler::handleHandshake(Packet2Handshake*)
{
}

void NetHandler::handleMobSpawn(Packet24MobSpawn*)
{
}

void NetHandler::handleUpdateTime(Packet4UpdateTime*)
{
}

void NetHandler::handleSpawnPosition(Packet6SpawnPosition*)
{
}

void NetHandler::handleEntityVelocity(Packet28EntityVelocity*)
{
}

void NetHandler::handleEntityMetadata(Packet40EntityMetadata*)
{
}

void NetHandler::handleAttachEntity(Packet39AttachEntity*)
{
}

void NetHandler::handleUseEntity(Packet7UseEntity*)
{
}

void NetHandler::handleEntityStatus(Packet38EntityStatus*)
{
}

void NetHandler::handleHealth(Packet8UpdateHealth*)
{
}

void NetHandler::handleRespawn(Packet9Respawn*)
{
}

void NetHandler::handleExplosion(Packet60Explosion*)
{
}

void NetHandler::handleOpenWindow(Packet100OpenWindow*)
{
}

void NetHandler::handleCloseWindow(Packet101CloseWindow*)
{
}

void NetHandler::handleWindowClick(Packet102WindowClick*)
{
}

void NetHandler::handleSetSlot(Packet103SetSlot*)
{
}

void NetHandler::handleWindowItems(Packet104WindowItems*)
{
}

void NetHandler::handleUpdateSign(Packet130UpdateSign*)
{
}

void NetHandler::handleUpdateProgressbar(Packet105UpdateProgressbar*)
{
}

void NetHandler::handlePlayerInventory(Packet5PlayerInventory*)
{
}

void NetHandler::handleContainerTransaction(Packet106Transaction*)
{
}

void NetHandler::handleEntityPainting(Packet25EntityPainting*)
{
}

void NetHandler::handleNotePlay(Packet54PlayNoteBlock*)
{
}

void NetHandler::handleStatistic(Packet200Statistic*)
{
}

void NetHandler::handleSleep(Packet17Sleep*)
{
}

void NetHandler::handleBed(Packet70Bed*)
{
}

void NetHandler::handleWeather(Packet71Weather*)
{
}

void NetHandler::handleItemData(Packet131MapData*)
{
}

void NetHandler::handleDoorChange(Packet61DoorChange*)
{
}

void NetHandler::handleServerPing(Packet254ServerPing*)
{
}

void NetHandler::handleEntityEffect(Packet41EntityEffect*)
{
}

void NetHandler::handleRemoveEntityEffect(Packet42RemoveEntityEffect*)
{
}

void NetHandler::handlePlayerInfo(Packet201PlayerInfo*)
{
}

void NetHandler::handleKeepAlive(Packet0KeepAlive*)
{
}

void NetHandler::handleExperience(Packet43Experience*)
{
}

void NetHandler::handleCreativeSetSlot(Packet107CreativeSetSlot*)
{
}

void NetHandler::handleEntityExpOrb(Packet26EntityExpOrb*)
{
}

void NetHandler::handleEnchantItem(Packet108EnchantItem*)
{
}

void NetHandler::func_44028_a(Packet250CustomPayload*)
{
}

} // namespace RevisionEngine