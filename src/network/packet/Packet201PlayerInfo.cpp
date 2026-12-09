#include "network/packet/Packet201PlayerInfo.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet201PlayerInfo::readPacketData(DataInputBuffer& datainputstream)
{
    playerName = readString(datainputstream, 16);
    isConnected = datainputstream.readByteOrEof() != 0;
    ping = datainputstream.readShort();
}

void Packet201PlayerInfo::writePacketData(DataOutputBuffer& dataoutputstream)
{
    writeString(playerName, dataoutputstream);
    dataoutputstream.writeByte(isConnected ? 1 : 0);
    dataoutputstream.writeShort(ping);
}

void Packet201PlayerInfo::processPacket(NetHandler* nethandler)
{
    nethandler->handlePlayerInfo(this);
}

int Packet201PlayerInfo::getPacketSize()
{
    return static_cast<int>(playerName.length()) + 2 + 1 + 2;
}

} // namespace RevisionEngine