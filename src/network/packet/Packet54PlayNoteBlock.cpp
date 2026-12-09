#include "network/packet/Packet54PlayNoteBlock.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet54PlayNoteBlock::readPacketData(DataInputBuffer& datainputstream)
{
    xLocation = datainputstream.readInt();
    yLocation = datainputstream.readShort();
    zLocation = datainputstream.readInt();
    instrumentType = datainputstream.readByteOrEof();
    pitch = datainputstream.readByteOrEof();
}

void Packet54PlayNoteBlock::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(xLocation);
    dataoutputstream.writeShort(yLocation);
    dataoutputstream.writeInt(zLocation);
    dataoutputstream.writeByte(instrumentType);
    dataoutputstream.writeByte(pitch);
}

void Packet54PlayNoteBlock::processPacket(NetHandler* nethandler)
{
    nethandler->handleNotePlay(this);
}

int Packet54PlayNoteBlock::getPacketSize()
{
    return 12;
}

} // namespace RevisionEngine