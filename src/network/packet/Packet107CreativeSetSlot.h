#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class ItemStack;
class NetHandler;

// Network packet 107: set a slot in creative mode.
class Packet107CreativeSetSlot : public Packet
{
public:
    Packet107CreativeSetSlot() = default;
    Packet107CreativeSetSlot(int i, ItemStack* itemstack);
    ~Packet107CreativeSetSlot() override;

    int getPacketId() const override
    {
        return 107;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int slot = 0;
    ItemStack* itemStack = nullptr;
};

} // namespace RevisionEngine