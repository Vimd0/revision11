#include "network/packet/Packet103SetSlot.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet103SetSlot::readPacketData(DataInputBuffer& datainputstream)
{
    windowId = datainputstream.readByteOrEof();
    itemSlot = datainputstream.readShort();
    myItemStack = func_40187_b(datainputstream);
}

void Packet103SetSlot::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(windowId);
    dataoutputstream.writeShort(itemSlot);
    writeItemStack(myItemStack, dataoutputstream);
}

void Packet103SetSlot::processPacket(NetHandler* nethandler)
{
    nethandler->handleSetSlot(this);
}

int Packet103SetSlot::getPacketSize()
{
    return 8;
}

} // namespace RevisionEngine