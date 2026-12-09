#pragma once

#include "network/packet/Packet.h"

#include <cstdint>

namespace RevisionEngine
{

class EntityItem;
class NetHandler;

// Network packet 21: spawn a dropped item entity.
class Packet21PickupSpawn : public Packet
{
public:
    Packet21PickupSpawn() = default;
    explicit Packet21PickupSpawn(EntityItem* entityitem);

    int getPacketId() const override
    {
        return 21;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    int xPosition;
    int yPosition;
    int zPosition;
    std::int8_t rotation;
    std::int8_t pitch;
    std::int8_t roll;
    int itemID;
    int count;
    int itemDamage;
};

} // namespace RevisionEngine