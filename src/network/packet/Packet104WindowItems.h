#pragma once

#include "network/packet/Packet.h"

#include <vector>

namespace RevisionEngine
{

class ItemStack;
class NetHandler;

// Network packet 104: send all container slots.
class Packet104WindowItems : public Packet
{
public:
    Packet104WindowItems() = default;

    int getPacketId() const override
    {
        return 104;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int windowId;
    std::vector<ItemStack*> itemStack;
};

} // namespace RevisionEngine