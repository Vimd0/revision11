#include "network/packet/Packet106Transaction.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet106Transaction::Packet106Transaction(int i, std::int16_t word0, bool flag)
{
    windowId = i;
    shortWindowId = word0;
    accepted = flag;
}

void Packet106Transaction::readPacketData(DataInputBuffer& datainputstream)
{
    windowId = datainputstream.readByteOrEof();
    shortWindowId = static_cast<std::int16_t>(datainputstream.readShort());
    accepted = datainputstream.readByteOrEof() != 0;
}

void Packet106Transaction::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(windowId);
    dataoutputstream.writeShort(shortWindowId);
    dataoutputstream.writeByte(accepted ? 1 : 0);
}

void Packet106Transaction::processPacket(NetHandler* nethandler)
{
    nethandler->handleContainerTransaction(this);
}

int Packet106Transaction::getPacketSize()
{
    return 4;
}

} // namespace RevisionEngine