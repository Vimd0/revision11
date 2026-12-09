#pragma once

#include "network/packet/Packet.h"

#include <cstdint>

namespace RevisionEngine
{

class NetHandler;

// Network packet 106: acknowledge a container action.
class Packet106Transaction : public Packet
{
public:
    Packet106Transaction() = default;
    Packet106Transaction(int i, std::int16_t word0, bool flag);

    int getPacketId() const override
    {
        return 106;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int windowId;
    std::int16_t shortWindowId;
    bool accepted;
};

} // namespace RevisionEngine