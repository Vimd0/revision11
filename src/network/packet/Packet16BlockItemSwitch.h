#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

class Packet16BlockItemSwitch : public Packet
{
public:
    Packet16BlockItemSwitch() = default;
    explicit Packet16BlockItemSwitch(int i);

    int getPacketId() const override
    {
        return 16;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int id;
};

} // namespace RevisionEngine