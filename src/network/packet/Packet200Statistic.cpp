#include "network/packet/Packet200Statistic.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet200Statistic::readPacketData(DataInputBuffer& datainputstream)
{
    statisticId = datainputstream.readInt();
    amount = datainputstream.readByteOrEof();
}

void Packet200Statistic::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(statisticId);
    dataoutputstream.writeByte(amount);
}

void Packet200Statistic::processPacket(NetHandler* nethandler)
{
    nethandler->handleStatistic(this);
}

int Packet200Statistic::getPacketSize()
{
    return 6;
}

} // namespace RevisionEngine