#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 50: load or unload a chunk on the client.
class Packet50PreChunk : public Packet
{
public:
    Packet50PreChunk();

    int getPacketId() const override
    {
        return 50;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int xPosition;
    int yPosition;
    bool mode;
};

} // namespace RevisionEngine