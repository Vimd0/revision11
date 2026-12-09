#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 23: spawn a vehicle or object entity.
class Packet23VehicleSpawn : public Packet
{
public:
    Packet23VehicleSpawn() = default;

    int getPacketId() const override
    {
        return 23;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    int xPosition;
    int yPosition;
    int zPosition;
    int speedX;
    int speedY;
    int speedZ;
    int type;
    int throwerEntityId;
};

} // namespace RevisionEngine