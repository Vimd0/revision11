#include "network/packet/Packet0KeepAlive.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet0KeepAlive::Packet0KeepAlive(int i) : randomId(i)
{
}

void Packet0KeepAlive::readPacketData(DataInputBuffer& datainputstream)
{
    randomId = datainputstream.readInt();
}

void Packet0KeepAlive::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(randomId);
}

void Packet0KeepAlive::processPacket(NetHandler* nethandler)
{
    nethandler->handleKeepAlive(this);
}

int Packet0KeepAlive::getPacketSize()
{
    return 4;
}

} // namespace RevisionEngine