#include "network/packet/Packet30Entity.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet30Entity::Packet30Entity() : entityId(0), xPosition(0), yPosition(0), zPosition(0), yaw(0), pitch(0), rotating(false)
{
}

void Packet30Entity::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
}

void Packet30Entity::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
}

void Packet30Entity::processPacket(NetHandler* nethandler)
{
    nethandler->handleEntity(this);
}

int Packet30Entity::getPacketSize()
{
    return 4;
}

} // namespace RevisionEngine