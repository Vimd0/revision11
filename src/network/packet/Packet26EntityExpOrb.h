#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 26: spawn an experience orb.
class Packet26EntityExpOrb : public Packet
{
public:
    Packet26EntityExpOrb() = default;

    int getPacketId() const override
    {
        return 26;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    int posX;
    int posY;
    int posZ;
    int count;
};

} // namespace RevisionEngine