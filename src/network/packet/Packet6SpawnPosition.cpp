#include "network/packet/Packet6SpawnPosition.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet6SpawnPosition::Packet6SpawnPosition(int i, int j, int k) : xPosition(i), yPosition(j), zPosition(k)
{
}

void Packet6SpawnPosition::readPacketData(DataInputBuffer& datainputstream)
{
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readInt();
    zPosition = datainputstream.readInt();
}

void Packet6SpawnPosition::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeInt(yPosition);
    dataoutputstream.writeInt(zPosition);
}

void Packet6SpawnPosition::processPacket(NetHandler* nethandler)
{
    nethandler->handleSpawnPosition(this);
}

int Packet6SpawnPosition::getPacketSize()
{
    return 12;
}

} // namespace RevisionEngine