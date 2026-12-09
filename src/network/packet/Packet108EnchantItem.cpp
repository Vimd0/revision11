#include "network/packet/Packet108EnchantItem.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet108EnchantItem::Packet108EnchantItem(int i, int j)
{
    windowId = i;
    enchantment = j;
}

void Packet108EnchantItem::readPacketData(DataInputBuffer& datainputstream)
{
    windowId = datainputstream.readByteOrEof();
    enchantment = datainputstream.readByteOrEof();
}

void Packet108EnchantItem::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(windowId);
    dataoutputstream.writeByte(enchantment);
}

void Packet108EnchantItem::processPacket(NetHandler* nethandler)
{
    nethandler->handleEnchantItem(this);
}

int Packet108EnchantItem::getPacketSize()
{
    return 2;
}

} // namespace RevisionEngine