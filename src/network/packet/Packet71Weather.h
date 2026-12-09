#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 71: lightning strike location.
class Packet71Weather : public Packet
{
public:
    Packet71Weather() = default;

    int getPacketId() const override
    {
        return 71;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityID;
    int posX;
    int posY;
    int posZ;
    int isLightningBolt;
};

} // namespace RevisionEngine