#pragma once

#include "network/packet/Packet.h"

#include <cstdint>

namespace RevisionEngine
{

class NetHandler;

// Network packet 38: entity status flag change.
class Packet38EntityStatus : public Packet
{
public:
    Packet38EntityStatus() = default;

    int getPacketId() const override
    {
        return 38;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    std::int8_t entityStatus;
};

} // namespace RevisionEngine