#pragma once

#include "network/packet/Packet.h"

#include <cstdint>
#include <vector>

namespace RevisionEngine
{

class NetHandler;

// Network packet 52: several block changes in one chunk.
class Packet52MultiBlockChange : public Packet
{
public:
    Packet52MultiBlockChange();

    int getPacketId() const override
    {
        return 52;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int xPosition;
    int zPosition;
    std::vector<std::int16_t> coordinateArray;
    std::vector<std::uint8_t> typeArray;
    std::vector<std::uint8_t> metadataArray;
    int size;
};

} // namespace RevisionEngine