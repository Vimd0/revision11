#include "network/packet/Packet9Respawn.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet9Respawn::Packet9Respawn() : mapSeed(0), respawnDimension(0), difficulty(0), worldHeight(0), creativeMode(0), field_46031_f(EnumWorldType::DEFAULT)
{
}

Packet9Respawn::Packet9Respawn(std::int8_t byte0, std::int8_t byte1, std::int64_t l, EnumWorldType enumworldtype, int i, int j) : mapSeed(l), respawnDimension(byte0), difficulty(byte1), worldHeight(i), creativeMode(j), field_46031_f(enumworldtype)
{
}

void Packet9Respawn::readPacketData(DataInputBuffer& datainputstream)
{
    respawnDimension = datainputstream.readByte();
    difficulty = datainputstream.readByte();
    creativeMode = datainputstream.readByte();
    worldHeight = datainputstream.readShort();
    mapSeed = datainputstream.readLong();
    const std::string s = readString(datainputstream, 16);
    const EnumWorldType* worldtype = func_46135_a(s);
    field_46031_f = worldtype != nullptr ? *worldtype : EnumWorldType::DEFAULT;
}

void Packet9Respawn::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(respawnDimension);
    dataoutputstream.writeByte(difficulty);
    dataoutputstream.writeByte(creativeMode);
    dataoutputstream.writeShort(worldHeight);
    dataoutputstream.writeLong(mapSeed);
    writeString(enumWorldTypeName(field_46031_f), dataoutputstream);
}

void Packet9Respawn::processPacket(NetHandler* nethandler)
{
    nethandler->handleRespawn(this);
}

int Packet9Respawn::getPacketSize()
{
    return 13 + static_cast<int>(std::string(enumWorldTypeName(field_46031_f)).size());
}

} // namespace RevisionEngine