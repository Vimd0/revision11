#include "network/Packet107CreativeSetSlot.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet107CreativeSetSlot::Packet107CreativeSetSlot(int i, ItemStack* itemstack) : itemStack(itemstack)
{
    slot = i;
}

void Packet107CreativeSetSlot::readPacketData(DataInputBuffer& datainputstream)
{
    slot = datainputstream.readShort();
    itemStack = func_40187_b(datainputstream);
}

void Packet107CreativeSetSlot::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeShort(slot);
    writeItemStack(itemStack, dataoutputstream);
}

void Packet107CreativeSetSlot::processPacket(NetHandler* nethandler)
{
    nethandler->handleCreativeSetSlot(this);
}

int Packet107CreativeSetSlot::getPacketSize()
{
    return 8;
}

} // namespace RevisionEngine