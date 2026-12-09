#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 53: change one block.
class Packet53BlockChange : public Packet
{
public:
    Packet53BlockChange();

    int getPacketId() const override
    {
        return 53;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int xPosition;
    int yPosition;
    int zPosition;
    int type;
    int metadata;
};

} // namespace RevisionEngine