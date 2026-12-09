#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 254: server list ping request.
class Packet254ServerPing : public Packet
{
public:
    Packet254ServerPing() = default;

    int getPacketId() const override
    {
        return 254;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;
};

} // namespace RevisionEngine