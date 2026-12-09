#include "network/packet/Packet41EntityEffect.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet41EntityEffect::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    effectId = static_cast<std::int8_t>(datainputstream.readByte());
    effectAmp = static_cast<std::int8_t>(datainputstream.readByte());
    duration = static_cast<std::int16_t>(datainputstream.readShort());
}

void Packet41EntityEffect::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeByte(effectId);
    dataoutputstream.writeByte(effectAmp);
    dataoutputstream.writeShort(duration);
}

void Packet41EntityEffect::processPacket(NetHandler* nethandler)
{
    nethandler->handleEntityEffect(this);
}

int Packet41EntityEffect::getPacketSize()
{
    return 8;
}

} // namespace RevisionEngine