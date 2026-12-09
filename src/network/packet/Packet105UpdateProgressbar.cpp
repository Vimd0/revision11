#include "network/packet/Packet105UpdateProgressbar.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet105UpdateProgressbar::readPacketData(DataInputBuffer& datainputstream)
{
    windowId = datainputstream.readByteOrEof();
    progressBar = datainputstream.readShort();
    progressBarValue = datainputstream.readShort();
}

void Packet105UpdateProgressbar::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(windowId);
    dataoutputstream.writeShort(progressBar);
    dataoutputstream.writeShort(progressBarValue);
}

void Packet105UpdateProgressbar::processPacket(NetHandler* nethandler)
{
    nethandler->handleUpdateProgressbar(this);
}

int Packet105UpdateProgressbar::getPacketSize()
{
    return 5;
}

} // namespace RevisionEngine