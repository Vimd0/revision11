#pragma once

#include "network/packet/Packet.h"

#include <cstdint>

namespace RevisionEngine
{

class Entity;
class NetHandler;

// Network packet 34: teleport an entity to absolute coordinates.
class Packet34EntityTeleport : public Packet
{
public:
    Packet34EntityTeleport() = default;
    explicit Packet34EntityTeleport(Entity* entity);

    int getPacketId() const override
    {
        return 34;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    int xPosition;
    int yPosition;
    int zPosition;
    std::int8_t yaw;
    std::int8_t pitch;
};

} // namespace RevisionEngine