#pragma once

#include "network/packet/Packet.h"

#include <cstdint>

namespace RevisionEngine
{

class NetHandler;

// Network packet 41: add a status effect to an entity.
class Packet41EntityEffect : public Packet
{
public:
    Packet41EntityEffect() = default;

    int getPacketId() const override
    {
        return 41;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    std::int8_t effectId;
    std::int8_t effectAmp;
    std::int16_t duration;
};

} // namespace RevisionEngine