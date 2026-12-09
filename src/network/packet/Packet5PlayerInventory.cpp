#include "network/packet/Packet5PlayerInventory.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet5PlayerInventory::readPacketData(DataInputBuffer& datainputstream)
{
    entityID = datainputstream.readInt();
    slot = datainputstream.readShort();
    itemID = datainputstream.readShort();
    itemDamage = datainputstream.readShort();
}

void Packet5PlayerInventory::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityID);
    dataoutputstream.writeShort(slot);
    dataoutputstream.writeShort(itemID);
    dataoutputstream.writeShort(itemDamage);
}

void Packet5PlayerInventory::processPacket(NetHandler* nethandler)
{
    nethandler->handlePlayerInventory(this);
}

int Packet5PlayerInventory::getPacketSize()
{
    return 8;
}

} // namespace RevisionEngine