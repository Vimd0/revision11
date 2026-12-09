#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 8: player health and hunger.
class Packet8UpdateHealth : public Packet
{
public:
    Packet8UpdateHealth() = default;
    Packet8UpdateHealth(int i, int j, float f);

    int getPacketId() const override
    {
        return 8;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int healthMP;
    int food;
    float foodSaturation;
};

} // namespace RevisionEngine