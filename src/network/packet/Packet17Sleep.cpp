#include "network/packet/Packet17Sleep.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet17Sleep::readPacketData(DataInputBuffer& datainputstream)
{
    entityID = datainputstream.readInt();
    field_22046_e = datainputstream.readByte();
    bedX = datainputstream.readInt();
    bedY = datainputstream.readByte();
    bedZ = datainputstream.readInt();
}

void Packet17Sleep::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityID);
    dataoutputstream.writeByte(field_22046_e);
    dataoutputstream.writeInt(bedX);
    dataoutputstream.writeByte(bedY);
    dataoutputstream.writeInt(bedZ);
}

void Packet17Sleep::processPacket(NetHandler* nethandler)
{
    nethandler->handleSleep(this);
}

int Packet17Sleep::getPacketSize()
{
    return 14;
}

} // namespace RevisionEngine