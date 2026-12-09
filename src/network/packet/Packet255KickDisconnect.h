#pragma once

#include "network/packet/Packet.h"

#include <string>

namespace RevisionEngine
{

class NetHandler;

// Network packet 255: disconnect with a reason.
class Packet255KickDisconnect : public Packet
{
public:
    Packet255KickDisconnect() = default;
    explicit Packet255KickDisconnect(const std::string& s);

    int getPacketId() const override
    {
        return 255;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    std::string reason;
};

} // namespace RevisionEngine