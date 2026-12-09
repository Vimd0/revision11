#include "network/packet/Packet42RemoveEntityEffect.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet42RemoveEntityEffect::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    effectId = static_cast<std::int8_t>(datainputstream.readByte());
}

void Packet42RemoveEntityEffect::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeByte(effectId);
}

void Packet42RemoveEntityEffect::processPacket(NetHandler* nethandler)
{
    nethandler->handleRemoveEntityEffect(this);
}

int Packet42RemoveEntityEffect::getPacketSize()
{
    return 5;
}

} // namespace RevisionEngine