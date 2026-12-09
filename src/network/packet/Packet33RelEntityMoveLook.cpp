#include "network/packet/Packet33RelEntityMoveLook.h"

namespace RevisionEngine
{

Packet33RelEntityMoveLook::Packet33RelEntityMoveLook()
{
    rotating = true;
}

void Packet33RelEntityMoveLook::readPacketData(DataInputBuffer& datainputstream)
{
    Packet30Entity::readPacketData(datainputstream);
    xPosition = static_cast<std::int8_t>(datainputstream.readByte());
    yPosition = static_cast<std::int8_t>(datainputstream.readByte());
    zPosition = static_cast<std::int8_t>(datainputstream.readByte());
    yaw = static_cast<std::int8_t>(datainputstream.readByte());
    pitch = static_cast<std::int8_t>(datainputstream.readByte());
}

void Packet33RelEntityMoveLook::writePacketData(DataOutputBuffer& dataoutputstream)
{
    Packet30Entity::writePacketData(dataoutputstream);
    dataoutputstream.writeByte(xPosition);
    dataoutputstream.writeByte(yPosition);
    dataoutputstream.writeByte(zPosition);
    dataoutputstream.writeByte(yaw);
    dataoutputstream.writeByte(pitch);
}

int Packet33RelEntityMoveLook::getPacketSize()
{
    return 9;
}

} // namespace RevisionEngine