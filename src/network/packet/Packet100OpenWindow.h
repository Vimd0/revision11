#pragma once

#include "network/packet/Packet.h"

#include <string>

namespace RevisionEngine
{

class NetHandler;

// Network packet 100: open a container window.
class Packet100OpenWindow : public Packet
{
public:
    Packet100OpenWindow() = default;

    int getPacketId() const override
    {
        return 100;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int windowId;
    int inventoryType;
    std::string windowTitle;
    int slotsCount;
};

} // namespace RevisionEngine