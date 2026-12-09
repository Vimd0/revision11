#include "network/packet/Packet28EntityVelocity.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet28EntityVelocity::Packet28EntityVelocity(int i, double d, double d1, double d2)
{
    entityId = i;
    const double d3 = 3.8999999999999999;
    if (d < -d3)
    {
        d = -d3;
    }
    if (d1 < -d3)
    {
        d1 = -d3;
    }
    if (d2 < -d3)
    {
        d2 = -d3;
    }
    if (d > d3)
    {
        d = d3;
    }
    if (d1 > d3)
    {
        d1 = d3;
    }
    if (d2 > d3)
    {
        d2 = d3;
    }
    motionX = static_cast<int>(d * 8000.0);
    motionY = static_cast<int>(d1 * 8000.0);
    motionZ = static_cast<int>(d2 * 8000.0);
}

void Packet28EntityVelocity::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    motionX = datainputstream.readShort();
    motionY = datainputstream.readShort();
    motionZ = datainputstream.readShort();
}

void Packet28EntityVelocity::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeShort(motionX);
    dataoutputstream.writeShort(motionY);
    dataoutputstream.writeShort(motionZ);
}

void Packet28EntityVelocity::processPacket(NetHandler* nethandler)
{
    nethandler->handleEntityVelocity(this);
}

int Packet28EntityVelocity::getPacketSize()
{
    return 10;
}

} // namespace RevisionEngine