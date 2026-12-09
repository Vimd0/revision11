#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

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