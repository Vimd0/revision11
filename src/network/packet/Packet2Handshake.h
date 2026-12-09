#pragma once

#include "network/packet/Packet.h"

#include <string>

namespace RevisionEngine
{

class NetHandler;

// Network packet 2: client handshake with its username.
class Packet2Handshake : public Packet
{
public:
    Packet2Handshake() = default;
    explicit Packet2Handshake(const std::string& s);

    int getPacketId() const override
    {
        return 2;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    std::string username;
};

} // namespace RevisionEngine