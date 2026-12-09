#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 5: held item change for an entity.
class Packet5PlayerInventory : public Packet
{
public:
    Packet5PlayerInventory() = default;

    int getPacketId() const override
    {
        return 5;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityID;
    int slot;
    int itemID;
    int itemDamage;
};

} // namespace RevisionEngine