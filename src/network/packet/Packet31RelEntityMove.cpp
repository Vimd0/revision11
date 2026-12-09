#include "network/packet/Packet31RelEntityMove.h"

namespace RevisionEngine
{

void Packet31RelEntityMove::readPacketData(DataInputBuffer& datainputstream)
{
    Packet30Entity::readPacketData(datainputstream);
    xPosition = static_cast<std::int8_t>(datainputstream.readByte());
    yPosition = static_cast<std::int8_t>(datainputstream.readByte());
    zPosition = static_cast<std::int8_t>(datainputstream.readByte());
}

void Packet31RelEntityMove::writePacketData(DataOutputBuffer& dataoutputstream)
{
    Packet30Entity::writePacketData(dataoutputstream);
    dataoutputstream.writeByte(xPosition);
    dataoutputstream.writeByte(yPosition);
    dataoutputstream.writeByte(zPosition);
}

int Packet31RelEntityMove::getPacketSize()
{
    return 7;
}

} // namespace RevisionEngine