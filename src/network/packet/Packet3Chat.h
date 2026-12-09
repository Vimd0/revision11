#pragma once

#include "network/packet/Packet.h"

#include <string>

namespace RevisionEngine
{

class NetHandler;

// Network packet 3: chat message.
class Packet3Chat : public Packet
{
public:
    Packet3Chat() = default;
    explicit Packet3Chat(const std::string& s);

    int getPacketId() const override
    {
        return 3;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    std::string message;
};

} // namespace RevisionEngine