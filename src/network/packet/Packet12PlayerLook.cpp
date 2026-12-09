#include "network/packet/Packet12PlayerLook.h"

namespace RevisionEngine
{

Packet12PlayerLook::Packet12PlayerLook()
{
    rotating = true;
}

Packet12PlayerLook::Packet12PlayerLook(float f, float f1, bool flag)
{
    yaw = f;
    pitch = f1;
    onGround = flag;
    rotating = true;
}

void Packet12PlayerLook::readPacketData(DataInputBuffer& datainputstream)
{
    yaw = datainputstream.readFloat();
    pitch = datainputstream.readFloat();
    Packet10Flying::readPacketData(datainputstream);
}

void Packet12PlayerLook::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeFloat(yaw);
    dataoutputstream.writeFloat(pitch);
    Packet10Flying::writePacketData(dataoutputstream);
}

int Packet12PlayerLook::getPacketSize()
{
    return 9;
}

} // namespace RevisionEngine