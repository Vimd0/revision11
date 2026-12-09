#include "network/packet/Packet4UpdateTime.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet4UpdateTime::readPacketData(DataInputBuffer& datainputstream)
{
    time = datainputstream.readLong();
}

void Packet4UpdateTime::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeLong(time);
}

void Packet4UpdateTime::processPacket(NetHandler* nethandler)
{
    nethandler->handleUpdateTime(this);
}

int Packet4UpdateTime::getPacketSize()
{
    return 8;
}

} // namespace RevisionEngine