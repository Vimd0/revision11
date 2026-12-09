#include "network/packet/Packet14BlockDig.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet14BlockDig::Packet14BlockDig(int i, int j, int k, int l, int i1) : xPosition(j), yPosition(k), zPosition(l), face(i1), status(i)
{
}

void Packet14BlockDig::readPacketData(DataInputBuffer& datainputstream)
{
    status = datainputstream.readUnsignedByte();
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readUnsignedByte();
    zPosition = datainputstream.readInt();
    face = datainputstream.readUnsignedByte();
}

void Packet14BlockDig::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(status);
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeByte(yPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeByte(face);
}

void Packet14BlockDig::processPacket(NetHandler* nethandler)
{
    nethandler->handleBlockDig(this);
}

int Packet14BlockDig::getPacketSize()
{
    return 11;
}

} // namespace RevisionEngine