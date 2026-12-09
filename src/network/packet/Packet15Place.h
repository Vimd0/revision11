#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class ItemStack;
class NetHandler;

// Network packet 15: place a block or use the held item.
class Packet15Place : public Packet
{
public:
    Packet15Place() = default;
    Packet15Place(int i, int j, int k, int l, ItemStack* itemstack);
    ~Packet15Place() override = default;

    int getPacketId() const override
    {
        return 15;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int xPosition;
    int yPosition;
    int zPosition;
    int direction;
    ItemStack* itemStack;
};

} // namespace RevisionEngine