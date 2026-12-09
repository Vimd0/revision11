#include "network/packet/Packet131MapData.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet131MapData::Packet131MapData()
{
    isChunkDataPacket = true;
}

void Packet131MapData::readPacketData(DataInputBuffer& datainputstream)
{
    itemID = static_cast<std::int16_t>(datainputstream.readShort());
    uniqueID = static_cast<std::int16_t>(datainputstream.readShort());
    const int length = datainputstream.readByteOrEof() & 0xff;
    itemData = datainputstream.readBytes(static_cast<std::size_t>(length));
}

void Packet131MapData::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeShort(itemID);
    dataoutputstream.writeShort(uniqueID);
    dataoutputstream.writeByte(static_cast<int>(itemData.size()));
    if (!itemData.empty())
    {
        dataoutputstream.writeBytes(itemData.data(), itemData.size());
    }
}

void Packet131MapData::processPacket(NetHandler* nethandler)
{
    nethandler->handleItemData(this);
}

int Packet131MapData::getPacketSize()
{
    return 4 + static_cast<int>(itemData.size());
}

} // namespace RevisionEngine