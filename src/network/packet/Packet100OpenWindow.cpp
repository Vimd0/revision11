#include "network/packet/Packet100OpenWindow.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet100OpenWindow::readPacketData(DataInputBuffer& datainputstream)
{
    windowId = datainputstream.readByteOrEof() & 0xff;
    inventoryType = datainputstream.readByteOrEof() & 0xff;
    windowTitle = readString(datainputstream, 16);
    slotsCount = datainputstream.readByteOrEof() & 0xff;
}

void Packet100OpenWindow::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(windowId & 0xff);
    dataoutputstream.writeByte(inventoryType & 0xff);
    writeString(windowTitle, dataoutputstream);
    dataoutputstream.writeByte(slotsCount & 0xff);
}

void Packet100OpenWindow::processPacket(NetHandler* nethandler)
{
    nethandler->handleOpenWindow(this);
}

int Packet100OpenWindow::getPacketSize()
{
    return 3 + static_cast<int>(windowTitle.length());
}

} // namespace RevisionEngine