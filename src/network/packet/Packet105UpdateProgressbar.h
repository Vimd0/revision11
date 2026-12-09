#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

class Packet105UpdateProgressbar : public Packet
{
public:
    Packet105UpdateProgressbar() = default;

    int getPacketId() const override
    {
        return 105;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int windowId;
    int progressBar;
    int progressBarValue;
};

} // namespace RevisionEngine