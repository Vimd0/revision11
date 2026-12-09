#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 7: attack or interact with an entity.
class Packet7UseEntity : public Packet
{
public:
    Packet7UseEntity() = default;
    Packet7UseEntity(int i, int j, int k);

    int getPacketId() const override
    {
        return 7;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int playerEntityId;
    int targetEntity;
    int isLeftClick;
};

} // namespace RevisionEngine