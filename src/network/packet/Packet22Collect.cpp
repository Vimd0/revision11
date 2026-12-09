#include "network/packet/Packet22Collect.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet22Collect::Packet22Collect(int i, int j) : collectedEntityId(i), collectorEntityId(j)
{
}

void Packet22Collect::readPacketData(DataInputBuffer& datainputstream)
{
    collectedEntityId = datainputstream.readInt();
    collectorEntityId = datainputstream.readInt();
}

void Packet22Collect::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(collectedEntityId);
    dataoutputstream.writeInt(collectorEntityId);
}

void Packet22Collect::processPacket(NetHandler* nethandler)
{
    nethandler->handleCollect(this);
}

int Packet22Collect::getPacketSize()
{
    return 8;
}

} // namespace RevisionEngine