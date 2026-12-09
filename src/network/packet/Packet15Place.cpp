#include "network/packet/Packet15Place.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet15Place::Packet15Place(int i, int j, int k, int l, ItemStack* itemstack) : xPosition(i), yPosition(j), zPosition(k), direction(l), itemStack(itemstack)
{
}

void Packet15Place::readPacketData(DataInputBuffer& datainputstream)
{
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readUnsignedByte();
    zPosition = datainputstream.readInt();
    direction = datainputstream.readUnsignedByte();
    itemStack = func_40187_b(datainputstream);
}

void Packet15Place::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeByte(yPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeByte(direction);
    writeItemStack(itemStack, dataoutputstream);
}

void Packet15Place::processPacket(NetHandler* nethandler)
{
    nethandler->handlePlace(this);
}

int Packet15Place::getPacketSize()
{
    return 15;
}

} // namespace RevisionEngine