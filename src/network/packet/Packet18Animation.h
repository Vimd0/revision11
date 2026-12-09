#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class Entity;
class NetHandler;

// Network packet 18: entity arm swing animation.
class Packet18Animation : public Packet
{
public:
    Packet18Animation() = default;
    Packet18Animation(Entity* entity, int i);

    int getPacketId() const override
    {
        return 18;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    int animate;
};

} // namespace RevisionEngine