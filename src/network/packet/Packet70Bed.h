#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 70: bed state, weather and time changes.
class Packet70Bed : public Packet
{
public:
    Packet70Bed() = default;

    static const char* bedChat[4];

    int getPacketId() const override
    {
        return 70;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int bedState;
    int gameMode;
};

} // namespace RevisionEngine