#include "network/packet/Packet32EntityLook.h"

namespace RevisionEngine
{

Packet32EntityLook::Packet32EntityLook()
{
    rotating = true;
}

void Packet32EntityLook::readPacketData(DataInputBuffer& datainputstream)
{
    Packet30Entity::readPacketData(datainputstream);
    yaw = static_cast<std::int8_t>(datainputstream.readByte());
    pitch = static_cast<std::int8_t>(datainputstream.readByte());
}

void Packet32EntityLook::writePacketData(DataOutputBuffer& dataoutputstream)
{
    Packet30Entity::writePacketData(dataoutputstream);
    dataoutputstream.writeByte(yaw);
    dataoutputstream.writeByte(pitch);
}

int Packet32EntityLook::getPacketSize()
{
    return 6;
}

} // namespace RevisionEngine