#include "network/packet/Packet38EntityStatus.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet38EntityStatus::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    entityStatus = static_cast<std::int8_t>(datainputstream.readByte());
}

void Packet38EntityStatus::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeByte(entityStatus);
}

void Packet38EntityStatus::processPacket(NetHandler* nethandler)
{
    nethandler->handleEntityStatus(this);
}

int Packet38EntityStatus::getPacketSize()
{
    return 5;
}

} // namespace RevisionEngine