#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 108: apply an enchantment.
class Packet108EnchantItem : public Packet
{
public:
    Packet108EnchantItem() = default;
    Packet108EnchantItem(int i, int j);

    int getPacketId() const override
    {
        return 108;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int windowId;
    int enchantment;
};

} // namespace RevisionEngine