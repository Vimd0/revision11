#include "network/packet/Packet250CustomPayload.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet250CustomPayload::readPacketData(DataInputBuffer& datainputstream)
{
    field_44012_a = readString(datainputstream, 16);
    field_44010_b = datainputstream.readShort();
    if (field_44010_b > 0 && field_44010_b < 32767)
    {
        field_44011_c = datainputstream.readBytes(static_cast<std::size_t>(field_44010_b));
    }
}

void Packet250CustomPayload::writePacketData(DataOutputBuffer& dataoutputstream)
{
    writeString(field_44012_a, dataoutputstream);
    dataoutputstream.writeShort(static_cast<std::int16_t>(field_44010_b));
    if (!field_44011_c.empty())
    {
        dataoutputstream.writeBytes(field_44011_c.data(), field_44011_c.size());
    }
}

void Packet250CustomPayload::processPacket(NetHandler* nethandler)
{
    nethandler->func_44028_a(this);
}

int Packet250CustomPayload::getPacketSize()
{
    return 2 + static_cast<int>(field_44012_a.length()) * 2 + 2 + field_44010_b;
}

} // namespace RevisionEngine