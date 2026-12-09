#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 200: increment a player statistic.
class Packet200Statistic : public Packet
{
public:
    Packet200Statistic() = default;

    int getPacketId() const override
    {
        return 200;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int statisticId;
    int amount;
};

} // namespace RevisionEngine