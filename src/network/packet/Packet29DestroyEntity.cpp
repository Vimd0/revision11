#include "network/packet/Packet29DestroyEntity.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet29DestroyEntity::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
}

void Packet29DestroyEntity::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
}

void Packet29DestroyEntity::processPacket(NetHandler* nethandler)
{
    nethandler->handleDestroyEntity(this);
}

int Packet29DestroyEntity::getPacketSize()
{
    return 4;
}

} // namespace RevisionEngine