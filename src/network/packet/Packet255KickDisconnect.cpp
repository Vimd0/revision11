#include "network/packet/Packet255KickDisconnect.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet255KickDisconnect::Packet255KickDisconnect(const std::string& s) : reason(s)
{
}

void Packet255KickDisconnect::readPacketData(DataInputBuffer& datainputstream)
{
    reason = readString(datainputstream, 256);
}

void Packet255KickDisconnect::writePacketData(DataOutputBuffer& dataoutputstream)
{
    writeString(reason, dataoutputstream);
}

void Packet255KickDisconnect::processPacket(NetHandler* nethandler)
{
    nethandler->handleKickDisconnect(this);
}

int Packet255KickDisconnect::getPacketSize()
{
    return static_cast<int>(reason.length());
}

} // namespace RevisionEngine