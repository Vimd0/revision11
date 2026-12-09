#include "network/packet/Packet102WindowClick.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet102WindowClick::Packet102WindowClick(int i, int j, int k, bool flag, ItemStack* itemstack, std::int16_t word0) : itemStack(itemstack)
{
    window_Id = i;
    inventorySlot = j;
    mouseClick = k;
    holdingShift = flag;
    action = word0;
}

void Packet102WindowClick::readPacketData(DataInputBuffer& datainputstream)
{
    window_Id = datainputstream.readByteOrEof();
    inventorySlot = datainputstream.readShort();
    mouseClick = static_cast<std::int8_t>(datainputstream.readByteOrEof());
    action = static_cast<std::int16_t>(datainputstream.readShort());
    holdingShift = datainputstream.readBoolean();
    itemStack = func_40187_b(datainputstream);
}

void Packet102WindowClick::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(window_Id);
    dataoutputstream.writeShort(inventorySlot);
    dataoutputstream.writeByte(mouseClick);
    dataoutputstream.writeShort(action);
    dataoutputstream.writeBoolean(holdingShift);
    writeItemStack(itemStack, dataoutputstream);
}

void Packet102WindowClick::processPacket(NetHandler* nethandler)
{
    nethandler->handleWindowClick(this);
}

int Packet102WindowClick::getPacketSize()
{
    return 11;
}

} // namespace RevisionEngine