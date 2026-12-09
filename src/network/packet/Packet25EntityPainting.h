#pragma once

#include "network/packet/Packet.h"

#include <string>

namespace RevisionEngine
{

class NetHandler;

// Network packet 25: spawn a painting.
class Packet25EntityPainting : public Packet
{
public:
    Packet25EntityPainting() = default;

    int getPacketId() const override
    {
        return 25;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    int xPosition;
    int yPosition;
    int zPosition;
    int direction;
    std::string title;
};

} // namespace RevisionEngine