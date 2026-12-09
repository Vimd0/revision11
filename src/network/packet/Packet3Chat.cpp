#include "network/packet/Packet3Chat.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet3Chat::Packet3Chat(const std::string& s)
{
    if (s.size() > 119)
    {
        message = s.substr(0, 119);
    }
    else
    {
        message = s;
    }
}

void Packet3Chat::readPacketData(DataInputBuffer& datainputstream)
{
    message = readString(datainputstream, 119);
}

void Packet3Chat::writePacketData(DataOutputBuffer& dataoutputstream)
{
    writeString(message, dataoutputstream);
}

void Packet3Chat::processPacket(NetHandler* nethandler)
{
    nethandler->handleChat(this);
}

int Packet3Chat::getPacketSize()
{
    return 2 + static_cast<int>(message.size()) * 2;
}

} // namespace RevisionEngine