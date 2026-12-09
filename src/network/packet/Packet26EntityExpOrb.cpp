#include "network/packet/Packet26EntityExpOrb.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet26EntityExpOrb::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    posX = datainputstream.readInt();
    posY = datainputstream.readInt();
    posZ = datainputstream.readInt();
    count = datainputstream.readShort();
}

void Packet26EntityExpOrb::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeInt(posX);
    dataoutputstream.writeInt(posY);
    dataoutputstream.writeInt(posZ);
    dataoutputstream.writeShort(count);
}

void Packet26EntityExpOrb::processPacket(NetHandler* nethandler)
{
    nethandler->handleEntityExpOrb(this);
}

int Packet26EntityExpOrb::getPacketSize()
{
    return 18;
}

} // namespace RevisionEngine