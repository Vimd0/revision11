#include "network/packet/Packet101CloseWindow.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet101CloseWindow::Packet101CloseWindow(int i)
{
    windowId = i;
}

void Packet101CloseWindow::readPacketData(DataInputBuffer& datainputstream)
{
    windowId = datainputstream.readByteOrEof();
}

void Packet101CloseWindow::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(windowId);
}

void Packet101CloseWindow::processPacket(NetHandler* nethandler)
{
    nethandler->handleCloseWindow(this);
}

int Packet101CloseWindow::getPacketSize()
{
    return 1;
}

} // namespace RevisionEngine