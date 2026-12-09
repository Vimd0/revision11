#include "network/packet/Packet130UpdateSign.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet130UpdateSign::Packet130UpdateSign()
{
    isChunkDataPacket = true;
}

Packet130UpdateSign::Packet130UpdateSign(int i, int j, int k, const std::array<std::string, 4>& as) : signLines(as)
{
    isChunkDataPacket = true;
    xPosition = i;
    yPosition = j;
    zPosition = k;
}

void Packet130UpdateSign::readPacketData(DataInputBuffer& datainputstream)
{
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readShort();
    zPosition = datainputstream.readInt();
    for (int i = 0; i < 4; i++)
    {
        signLines[static_cast<std::size_t>(i)] = readString(datainputstream, 15);
    }
}

void Packet130UpdateSign::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeShort(yPosition);
    dataoutputstream.writeInt(zPosition);
    for (int i = 0; i < 4; i++)
    {
        writeString(signLines[static_cast<std::size_t>(i)], dataoutputstream);
    }
}

void Packet130UpdateSign::processPacket(NetHandler* nethandler)
{
    nethandler->handleUpdateSign(this);
}

int Packet130UpdateSign::getPacketSize()
{
    int i = 0;
    for (int j = 0; j < 4; j++)
    {
        i += static_cast<int>(signLines[static_cast<std::size_t>(j)].length());
    }
    return i;
}

} // namespace RevisionEngine