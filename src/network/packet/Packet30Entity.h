#pragma once

#include "network/packet/Packet.h"

#include <cstdint>

namespace RevisionEngine
{

class NetHandler;

// Network packet 30: move an entity by a relative offset.
class Packet30Entity : public Packet
{
public:
    Packet30Entity();

    int getPacketId() const override
    {
        return 30;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    std::int8_t xPosition;
    std::int8_t yPosition;
    std::int8_t zPosition;
    std::int8_t yaw;
    std::int8_t pitch;
    bool rotating;
};

} // namespace RevisionEngine