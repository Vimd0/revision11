#include "network/packet/Packet254ServerPing.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet254ServerPing::readPacketData(DataInputBuffer&)
{
}

void Packet254ServerPing::writePacketData(DataOutputBuffer&)
{
}

void Packet254ServerPing::processPacket(NetHandler* nethandler)
{
    nethandler->handleServerPing(this);
}

int Packet254ServerPing::getPacketSize()
{
    return 0;
}

} // namespace RevisionEngine