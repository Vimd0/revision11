#include "network/packet/Packet13PlayerLookMove.h"

namespace RevisionEngine
{

Packet13PlayerLookMove::Packet13PlayerLookMove()
{
    rotating = true;
    moving = true;
}

Packet13PlayerLookMove::Packet13PlayerLookMove(double d, double d1, double d2, double d3, float f, float f1, bool flag)
{
    xPosition = d;
    yPosition = d1;
    stance = d2;
    zPosition = d3;
    yaw = f;
    pitch = f1;
    onGround = flag;
    rotating = true;
    moving = true;
}

void Packet13PlayerLookMove::readPacketData(DataInputBuffer& datainputstream)
{
    xPosition = datainputstream.readDouble();
    yPosition = datainputstream.readDouble();
    stance = datainputstream.readDouble();
    zPosition = datainputstream.readDouble();
    yaw = datainputstream.readFloat();
    pitch = datainputstream.readFloat();
    Packet10Flying::readPacketData(datainputstream);
}

void Packet13PlayerLookMove::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeDouble(xPosition);
    dataoutputstream.writeDouble(yPosition);
    dataoutputstream.writeDouble(stance);
    dataoutputstream.writeDouble(zPosition);
    dataoutputstream.writeFloat(yaw);
    dataoutputstream.writeFloat(pitch);
    Packet10Flying::writePacketData(dataoutputstream);
}

int Packet13PlayerLookMove::getPacketSize()
{
    return 41;
}

} // namespace RevisionEngine