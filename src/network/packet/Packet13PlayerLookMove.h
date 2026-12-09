#pragma once

#include "network/packet/Packet10Flying.h"

namespace RevisionEngine
{

// Network packet 13: player position and look angles.
class Packet13PlayerLookMove : public Packet10Flying
{
public:
    Packet13PlayerLookMove();
    Packet13PlayerLookMove(double d, double d1, double d2, double d3, float f, float f1, bool flag);

    int getPacketId() const override
    {
        return 13;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    int getPacketSize() override;
};

} // namespace RevisionEngine