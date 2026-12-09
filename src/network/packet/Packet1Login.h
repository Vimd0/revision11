#pragma once

#include "network/packet/Packet.h"
#include "world/level/EnumWorldType.h"

#include <cstdint>
#include <string>

namespace RevisionEngine
{

class NetHandler;

// Network packet 1: login response with world and player settings.
class Packet1Login : public Packet
{
public:
    Packet1Login();
    Packet1Login(const std::string& s, int i);

    int getPacketId() const override
    {
        return 1;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int protocolVersion;
    std::string username;
    std::int64_t mapSeed;
    EnumWorldType field_46032_d;
    int serverMode;
    std::int8_t worldType;
    std::int8_t difficultySetting;
    std::int8_t worldHeight;
    std::int8_t maxPlayers;
    std::int8_t playerSkin;
    std::int8_t playerNumber;
};

} // namespace RevisionEngine