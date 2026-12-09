#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 101: close a container window.
class Packet101CloseWindow : public Packet
{
public:
    Packet101CloseWindow() = default;
    explicit Packet101CloseWindow(int i);

    int getPacketId() const override
    {
        return 101;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int windowId;
};

} // namespace RevisionEngine