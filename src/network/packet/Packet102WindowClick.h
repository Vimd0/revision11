#pragma once

#include "network/packet/Packet.h"

#include <cstdint>

namespace RevisionEngine
{

class ItemStack;
class NetHandler;

// Network packet 102: click inside a container window.
class Packet102WindowClick : public Packet
{
public:
    Packet102WindowClick() = default;
    Packet102WindowClick(int i, int j, int k, bool flag, ItemStack* itemstack, std::int16_t word0);

    int getPacketId() const override
    {
        return 102;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int window_Id;
    int inventorySlot;
    int mouseClick;
    std::int16_t action;
    ItemStack* itemStack;
    bool holdingShift;
};

} // namespace RevisionEngine