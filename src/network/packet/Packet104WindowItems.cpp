#include "network/packet/Packet104WindowItems.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet104WindowItems::readPacketData(DataInputBuffer& datainputstream)
{
    windowId = datainputstream.readByteOrEof();
    const std::int16_t word0 = static_cast<std::int16_t>(datainputstream.readShort());
    itemStack.clear();
    itemStack.reserve(static_cast<std::size_t>(word0));
    for (int i = 0; i < word0; i++)
    {
        itemStack.push_back(func_40187_b(datainputstream));
    }
}

void Packet104WindowItems::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(windowId);
    dataoutputstream.writeShort(static_cast<std::int16_t>(itemStack.size()));
    for (const auto& stack : itemStack)
    {
        writeItemStack(stack, dataoutputstream);
    }
}

void Packet104WindowItems::processPacket(NetHandler* nethandler)
{
    nethandler->handleWindowItems(this);
}

int Packet104WindowItems::getPacketSize()
{
    return 3 + static_cast<int>(itemStack.size()) * 5;
}

} // namespace RevisionEngine