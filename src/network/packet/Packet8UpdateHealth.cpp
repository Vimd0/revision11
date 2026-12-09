#include "network/packet/Packet8UpdateHealth.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet8UpdateHealth::Packet8UpdateHealth(int i, int j, float f) : healthMP(i), food(j), foodSaturation(f)
{
}

void Packet8UpdateHealth::readPacketData(DataInputBuffer& datainputstream)
{
    healthMP = datainputstream.readShort();
    food = datainputstream.readShort();
    foodSaturation = datainputstream.readFloat();
}

void Packet8UpdateHealth::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeShort(healthMP);
    dataoutputstream.writeShort(food);
    dataoutputstream.writeFloat(foodSaturation);
}

void Packet8UpdateHealth::processPacket(NetHandler* nethandler)
{
    nethandler->handleHealth(this);
}

int Packet8UpdateHealth::getPacketSize()
{
    return 8;
}

} // namespace RevisionEngine