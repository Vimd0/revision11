#include "network/packet/Packet52MultiBlockChange.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet52MultiBlockChange::Packet52MultiBlockChange()
{
    isChunkDataPacket = true;
}

void Packet52MultiBlockChange::readPacketData(DataInputBuffer& datainputstream)
{
    xPosition = datainputstream.readInt();
    zPosition = datainputstream.readInt();
    size = datainputstream.readShort() & 0xffff;
    coordinateArray.resize(static_cast<std::size_t>(size));
    typeArray.resize(static_cast<std::size_t>(size));
    metadataArray.resize(static_cast<std::size_t>(size));
    for (int i = 0; i < size; i++)
    {
        coordinateArray[static_cast<std::size_t>(i)] = static_cast<std::int16_t>(datainputstream.readShort());
    }
    datainputstream.readFully(typeArray.data(), static_cast<std::size_t>(size));
    datainputstream.readFully(metadataArray.data(), static_cast<std::size_t>(size));
}

void Packet52MultiBlockChange::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeShort(static_cast<std::int16_t>(size));
    for (int i = 0; i < size; i++)
    {
        dataoutputstream.writeShort(coordinateArray[static_cast<std::size_t>(i)]);
    }
    dataoutputstream.writeBytes(typeArray.data(), static_cast<std::size_t>(size));
    dataoutputstream.writeBytes(metadataArray.data(), static_cast<std::size_t>(size));
}

void Packet52MultiBlockChange::processPacket(NetHandler* nethandler)
{
    nethandler->handleMultiBlockChange(this);
}

int Packet52MultiBlockChange::getPacketSize()
{
    return 10 + size * 4;
}

} // namespace RevisionEngine