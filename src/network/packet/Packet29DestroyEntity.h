#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 29: remove entities from the world.
class Packet29DestroyEntity : public Packet
{
public:
    Packet29DestroyEntity() = default;

    int getPacketId() const override
    {
        return 29;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
};

} // namespace RevisionEngine