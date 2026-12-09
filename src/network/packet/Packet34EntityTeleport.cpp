#include "network/packet/Packet34EntityTeleport.h"

#include "world/entity/Entity.h"
#include "network/NetHandler.h"
#include "util/MathHelper.h"
using RevisionEngine::util::MathHelper;

namespace RevisionEngine
{

Packet34EntityTeleport::Packet34EntityTeleport(Entity* entity)
{
    entityId = entity->entityId;
    xPosition = MathHelper::floor_double(entity->posX * 32.0);
    yPosition = MathHelper::floor_double(entity->posY * 32.0);
    zPosition = MathHelper::floor_double(entity->posZ * 32.0);
    yaw = static_cast<std::int8_t>(static_cast<int>((entity->rotationYaw * 256.0f) / 360.0f));
    pitch = static_cast<std::int8_t>(static_cast<int>((entity->rotationPitch * 256.0f) / 360.0f));
}

void Packet34EntityTeleport::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readInt();
    zPosition = datainputstream.readInt();
    yaw = static_cast<std::int8_t>(datainputstream.readUnsignedByte());
    pitch = static_cast<std::int8_t>(datainputstream.readUnsignedByte());
}

void Packet34EntityTeleport::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeInt(yPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeByte(yaw);
    dataoutputstream.writeByte(pitch);
}

void Packet34EntityTeleport::processPacket(NetHandler* nethandler)
{
    nethandler->handleEntityTeleport(this);
}

int Packet34EntityTeleport::getPacketSize()
{
    return 34;
}

} // namespace RevisionEngine
