#include "network/packet/Packet11PlayerPosition.h"

namespace RevisionEngine
{

Packet11PlayerPosition::Packet11PlayerPosition()
{
    moving = true;
}

Packet11PlayerPosition::Packet11PlayerPosition(double d, double d1, double d2, double d3, bool flag)
{
    xPosition = d;
    yPosition = d1;
    stance = d2;
    zPosition = d3;
    onGround = flag;
    moving = true;
}

void Packet11PlayerPosition::readPacketData(DataInputBuffer& datainputstream)
{
    xPosition = datainputstream.readDouble();
    yPosition = datainputstream.readDouble();
    stance = datainputstream.readDouble();
    zPosition = datainputstream.readDouble();
    Packet10Flying::readPacketData(datainputstream);
}

void Packet11PlayerPosition::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeDouble(xPosition);
    dataoutputstream.writeDouble(yPosition);
    dataoutputstream.writeDouble(stance);
    dataoutputstream.writeDouble(zPosition);
    Packet10Flying::writePacketData(dataoutputstream);
}

int Packet11PlayerPosition::getPacketSize()
{
    return 33;
}

} // namespace RevisionEngine