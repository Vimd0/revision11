#include "network/packet/Packet24MobSpawn.h"

#include "world/entity/DataWatcher.h"
#include "world/entity/EntityList.h"
#include "world/entity/EntityLiving.h"
#include "network/NetHandler.h"
#include "util/MathHelper.h"
using RevisionEngine::util::MathHelper;

namespace RevisionEngine
{

Packet24MobSpawn::Packet24MobSpawn(EntityLiving* entityliving) : metaData(nullptr)
{
    entityId = entityliving->entityId;
    type = EntityList::getEntityID(entityliving);
    xPosition = MathHelper::floor_double(entityliving->posX * 32.0);
    yPosition = MathHelper::floor_double(entityliving->posY * 32.0);
    zPosition = MathHelper::floor_double(entityliving->posZ * 32.0);
    yaw = static_cast<std::int8_t>(static_cast<int>((entityliving->rotationYaw * 256.0f) / 360.0f));
    pitch = static_cast<std::int8_t>(static_cast<int>((entityliving->rotationPitch * 256.0f) / 360.0f));
    metaData = entityliving->getDataWatcher();
}

void Packet24MobSpawn::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    type = datainputstream.readByte() & 0xff;
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readInt();
    zPosition = datainputstream.readInt();
    yaw = static_cast<std::int8_t>(datainputstream.readByte());
    pitch = static_cast<std::int8_t>(datainputstream.readByte());
    receivedMetadata = DataWatcher::readWatchableObjects(datainputstream);
}

void Packet24MobSpawn::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeByte(type & 0xff);
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeInt(yPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeByte(yaw);
    dataoutputstream.writeByte(pitch);
    if (metaData != nullptr)
    {
        metaData->writeWatchableObjects(dataoutputstream);
    }
    else
    {
        dataoutputstream.writeByte(127);
    }
}

void Packet24MobSpawn::processPacket(NetHandler* nethandler)
{
    nethandler->handleMobSpawn(this);
}

int Packet24MobSpawn::getPacketSize()
{
    return 20;
}

const std::vector<WatchableObject>& Packet24MobSpawn::getMetadata() const
{
    return receivedMetadata;
}

} // namespace RevisionEngine
