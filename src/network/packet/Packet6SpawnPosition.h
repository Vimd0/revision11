#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 6: world spawn position.
class Packet6SpawnPosition : public Packet
{
public:
    Packet6SpawnPosition() = default;
    Packet6SpawnPosition(int i, int j, int k);

    int getPacketId() const override
    {
        return 6;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int xPosition;
    int yPosition;
    int zPosition;
};

} // namespace RevisionEngine