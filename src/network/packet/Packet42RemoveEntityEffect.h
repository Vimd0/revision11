#pragma once

#include "network/packet/Packet.h"

#include <cstdint>

namespace RevisionEngine
{

class NetHandler;

// Network packet 42: remove a status effect from an entity.
class Packet42RemoveEntityEffect : public Packet
{
public:
    Packet42RemoveEntityEffect() = default;

    int getPacketId() const override
    {
        return 42;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    std::int8_t effectId;
};

} // namespace RevisionEngine