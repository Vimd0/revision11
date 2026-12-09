#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class Entity;
class NetHandler;

class Packet19EntityAction : public Packet
{
public:
    Packet19EntityAction() = default;
    Packet19EntityAction(Entity* entity, int i);

    int getPacketId() const override
    {
        return 19;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    int state;
};

} // namespace RevisionEngine