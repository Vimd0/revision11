#include "network/packet/Packet10Flying.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet10Flying::Packet10Flying() : xPosition(0.0), yPosition(0.0), zPosition(0.0), stance(0.0), yaw(0.0f), pitch(0.0f), onGround(false), moving(false), rotating(false)
{
}

Packet10Flying::Packet10Flying(bool flag) : xPosition(0.0), yPosition(0.0), zPosition(0.0), stance(0.0), yaw(0.0f), pitch(0.0f), onGround(flag), moving(false), rotating(false)
{
}

void Packet10Flying::readPacketData(DataInputBuffer& datainputstream)
{
    const int flags = datainputstream.readUnsignedByte();
    onGround = (flags & 0x01) != 0;
    moving = (flags & 0x02) != 0;
    rotating = (flags & 0x04) != 0;
    if (moving)
    {
        xPosition = datainputstream.readDouble();
        yPosition = datainputstream.readDouble();
        zPosition = datainputstream.readDouble();
        stance = datainputstream.readDouble();
    }
    if (rotating)
    {
        yaw = datainputstream.readFloat();
        pitch = datainputstream.readFloat();
    }
}

void Packet10Flying::writePacketData(DataOutputBuffer& dataoutputstream)
{
    int flags = 0;
    if (onGround)
    {
        flags |= 0x01;
    }
    if (moving)
    {
        flags |= 0x02;
    }
    if (rotating)
    {
        flags |= 0x04;
    }
    dataoutputstream.writeByte(flags);
    if (moving)
    {
        dataoutputstream.writeDouble(xPosition);
        dataoutputstream.writeDouble(yPosition);
        dataoutputstream.writeDouble(zPosition);
        dataoutputstream.writeDouble(stance);
    }
    if (rotating)
    {
        dataoutputstream.writeFloat(yaw);
        dataoutputstream.writeFloat(pitch);
    }
}

void Packet10Flying::processPacket(NetHandler* nethandler)
{
    nethandler->handleFlying(this);
}

int Packet10Flying::getPacketSize()
{
    int size = 1; // flags byte
    if (moving)
    {
        size += 32; // x, y, z, stance (4 x double)
    }
    if (rotating)
    {
        size += 8; // yaw, pitch (2 x float)
    }
    return size;
}

} // namespace RevisionEngine