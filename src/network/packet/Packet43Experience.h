#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 43: experience bar and level.
class Packet43Experience : public Packet
{
public:
    Packet43Experience() = default;

    int getPacketId() const override
    {
        return 43;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    float experience;
    int experienceTotal;
    int experienceLevel;
};

} // namespace RevisionEngine