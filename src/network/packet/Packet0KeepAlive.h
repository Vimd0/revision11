#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 0: keeps an idle connection alive.
class Packet0KeepAlive : public Packet
{
public:
    Packet0KeepAlive() = default;
    explicit Packet0KeepAlive(int i);

    int getPacketId() const override
    {
        return 0;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int randomId = 0;
};

} // namespace RevisionEngine