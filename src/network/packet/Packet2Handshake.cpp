#include "network/packet/Packet2Handshake.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet2Handshake::Packet2Handshake(const std::string& s) : username(s)
{
}

void Packet2Handshake::readPacketData(DataInputBuffer& datainputstream)
{
    username = readString(datainputstream, 32);
}

void Packet2Handshake::writePacketData(DataOutputBuffer& dataoutputstream)
{
    writeString(username, dataoutputstream);
}

void Packet2Handshake::processPacket(NetHandler* nethandler)
{
    nethandler->handleHandshake(this);
}

int Packet2Handshake::getPacketSize()
{
    return 4 + static_cast<int>(username.size()) + 4;
}

} // namespace RevisionEngine