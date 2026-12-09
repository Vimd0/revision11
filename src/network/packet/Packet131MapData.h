#pragma once

#include "network/packet/Packet.h"

#include <cstdint>
#include <vector>

namespace RevisionEngine
{

class NetHandler;

// Network packet 131: map item colour data.
class Packet131MapData : public Packet
{
public:
    Packet131MapData();

    int getPacketId() const override
    {
        return 131;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    std::int16_t itemID;
    std::int16_t uniqueID;
    std::vector<std::uint8_t> itemData;
};

} // namespace RevisionEngine