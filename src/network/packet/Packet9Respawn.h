#pragma once

#include "network/packet/Packet.h"
#include "world/level/EnumWorldType.h"

#include <cstdint>

namespace RevisionEngine
{

class NetHandler;

// Network packet 9: respawn or dimension change.
class Packet9Respawn : public Packet
{
public:
    Packet9Respawn();
    Packet9Respawn(std::int8_t byte0, std::int8_t byte1, std::int64_t l, EnumWorldType enumworldtype, int i, int j);

    int getPacketId() const override
    {
        return 9;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    std::int64_t mapSeed;
    int respawnDimension;
    int difficulty;
    int worldHeight;
    int creativeMode;
    EnumWorldType field_46031_f;
};

} // namespace RevisionEngine