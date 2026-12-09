#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 28: set an entity's motion.
class Packet28EntityVelocity : public Packet
{
public:
    Packet28EntityVelocity() = default;
    Packet28EntityVelocity(int i, double d, double d1, double d2);

    int getPacketId() const override
    {
        return 28;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    int motionX;
    int motionY;
    int motionZ;
};

} // namespace RevisionEngine