#pragma once

#include "network/packet/Packet.h"

#include <string>

namespace RevisionEngine
{

class NetHandler;

// Network packet 201: add or remove a tab-list player.
class Packet201PlayerInfo : public Packet
{
public:
    Packet201PlayerInfo() = default;
    Packet201PlayerInfo(const std::string& name, bool online, int ping) : playerName(name), isConnected(online), ping(ping)
    {
    }

    int getPacketId() const override
    {
        return 201;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    std::string playerName;
    bool isConnected;
    int ping;
};

} // namespace RevisionEngine