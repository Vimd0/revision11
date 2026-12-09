#include "network/packet/Packet50PreChunk.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet50PreChunk::Packet50PreChunk()
{
    isChunkDataPacket = false;
}

void Packet50PreChunk::readPacketData(DataInputBuffer& datainputstream)
{
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readInt();
    mode = datainputstream.readByteOrEof() != 0;
}

void Packet50PreChunk::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeInt(yPosition);
    dataoutputstream.writeByte(mode ? 1 : 0);
}

void Packet50PreChunk::processPacket(NetHandler* nethandler)
{
    nethandler->handlePreChunk(this);
}

int Packet50PreChunk::getPacketSize()
{
    return 9;
}

} // namespace RevisionEngine