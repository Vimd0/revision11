#include "network/packet/Packet53BlockChange.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet53BlockChange::Packet53BlockChange()
{
    isChunkDataPacket = true;
}

void Packet53BlockChange::readPacketData(DataInputBuffer& datainputstream)
{
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readByteOrEof();
    zPosition = datainputstream.readInt();
    type = datainputstream.readByteOrEof();
    metadata = datainputstream.readByteOrEof();
}

void Packet53BlockChange::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeByte(yPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeByte(type);
    dataoutputstream.writeByte(metadata);
}

void Packet53BlockChange::processPacket(NetHandler* nethandler)
{
    nethandler->handleBlockChange(this);
}

int Packet53BlockChange::getPacketSize()
{
    return 11;
}

} // namespace RevisionEngine