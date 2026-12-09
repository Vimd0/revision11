#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 22: one entity collects an item.
class Packet22Collect : public Packet
{
public:
    Packet22Collect() = default;
    Packet22Collect(int i, int j);

    int getPacketId() const override
    {
        return 22;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int collectedEntityId;
    int collectorEntityId;
};

} // namespace RevisionEngine