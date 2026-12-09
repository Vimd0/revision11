#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 14: start, stop or finish breaking a block.
class Packet14BlockDig : public Packet
{
public:
    Packet14BlockDig() = default;
    Packet14BlockDig(int i, int j, int k, int l, int i1);

    int getPacketId() const override
    {
        return 14;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int xPosition;
    int yPosition;
    int zPosition;
    int face;
    int status;
};

} // namespace RevisionEngine