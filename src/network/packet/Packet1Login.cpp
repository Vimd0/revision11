#include "network/packet/Packet1Login.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet1Login::Packet1Login() : protocolVersion(0), mapSeed(0), field_46032_d(EnumWorldType::DEFAULT), serverMode(0), worldType(0), difficultySetting(0), worldHeight(0), maxPlayers(0), playerSkin(0), playerNumber(0)
{
}

Packet1Login::Packet1Login(const std::string& s, int i) : protocolVersion(i), username(s), mapSeed(0), field_46032_d(EnumWorldType::DEFAULT), serverMode(0), worldType(0), difficultySetting(0), worldHeight(0), maxPlayers(0), playerSkin(0), playerNumber(0)
{
}

void Packet1Login::readPacketData(DataInputBuffer& datainputstream)
{
    protocolVersion = datainputstream.readInt();
    username = readString(datainputstream, 16);
    mapSeed = datainputstream.readLong();
    const std::string s = readString(datainputstream, 16);
    const EnumWorldType* worldtype = func_46135_a(s);
    field_46032_d = worldtype != nullptr ? *worldtype : EnumWorldType::DEFAULT;
    serverMode = datainputstream.readInt();
    worldType = static_cast<std::int8_t>(datainputstream.readByte());
    difficultySetting = static_cast<std::int8_t>(datainputstream.readByte());
    worldHeight = static_cast<std::int8_t>(datainputstream.readByte());
    maxPlayers = static_cast<std::int8_t>(datainputstream.readByte());
    playerSkin = static_cast<std::int8_t>(datainputstream.readByte());
    playerNumber = static_cast<std::int8_t>(datainputstream.readByte());
}

void Packet1Login::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(protocolVersion);
    writeString(username, dataoutputstream);
    dataoutputstream.writeLong(mapSeed);
    writeString(enumWorldTypeName(field_46032_d), dataoutputstream);
    dataoutputstream.writeInt(serverMode);
    dataoutputstream.writeByte(worldType);
    dataoutputstream.writeByte(difficultySetting);
    dataoutputstream.writeByte(worldHeight);
    dataoutputstream.writeByte(maxPlayers);
    dataoutputstream.writeByte(playerSkin);
    dataoutputstream.writeByte(playerNumber);
}

void Packet1Login::processPacket(NetHandler* nethandler)
{
    nethandler->handleLogin(this);
}

int Packet1Login::getPacketSize()
{
    const int i = static_cast<int>(std::string(enumWorldTypeName(field_46032_d)).size());
    return 4 + static_cast<int>(username.size()) + 4 + 7 + 4 + i + 2;
}

} // namespace RevisionEngine