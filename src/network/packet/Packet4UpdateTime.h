#pragma once

#include "network/packet/Packet.h"

#include <cstdint>

namespace RevisionEngine
{

class NetHandler;

class Packet4UpdateTime : public Packet
{
public:
    Packet4UpdateTime() = default;

    int getPacketId() const override
    {
        return 4;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    std::int64_t time;
};

} // namespace RevisionEngine