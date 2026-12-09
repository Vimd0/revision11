#pragma once

#include "network/packet/Packet.h"

#include <array>
#include <vector>

namespace RevisionEngine
{

class NetHandler;

// Network packet 60: explosion and destroyed blocks.
class Packet60Explosion : public Packet
{
public:
    Packet60Explosion() = default;

    int getPacketId() const override
    {
        return 60;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    double explosionX;
    double explosionY;
    double explosionZ;
    float explosionSize;
    std::vector<std::array<int, 3>> destroyedBlockPositions;
};

} // namespace RevisionEngine