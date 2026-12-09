#pragma once

#include "network/packet/Packet.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class NetHandler;

// Network packet 250: plugin channel payload.
class Packet250CustomPayload : public Packet
{
public:
    Packet250CustomPayload() = default;

    int getPacketId() const override
    {
        return 250;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    std::string field_44012_a;
    int field_44010_b;
    std::vector<std::uint8_t> field_44011_c;
};

} // namespace RevisionEngine