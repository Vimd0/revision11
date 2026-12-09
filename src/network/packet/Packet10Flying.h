#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 10: player position and orientation.
class Packet10Flying : public Packet
{
public:
    Packet10Flying();
    explicit Packet10Flying(bool flag);

    int getPacketId() const override
    {
        return 10;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    double xPosition;
    double yPosition;
    double zPosition;
    double stance;
    float yaw;
    float pitch;
    bool onGround;
    bool moving;
    bool rotating;
};

} // namespace RevisionEngine