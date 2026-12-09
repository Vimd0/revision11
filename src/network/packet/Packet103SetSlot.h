#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class ItemStack;
class NetHandler;

// Network packet 103: set one container slot.
class Packet103SetSlot : public Packet
{
public:
    Packet103SetSlot() = default;

    int getPacketId() const override
    {
        return 103;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int windowId;
    int itemSlot;
    ItemStack* myItemStack;
};

} // namespace RevisionEngine