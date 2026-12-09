#pragma once

#include "network/packet/Packet10Flying.h"

namespace RevisionEngine
{

// Network packet 11: player position only.
class Packet11PlayerPosition : public Packet10Flying
{
public:
    Packet11PlayerPosition();
    Packet11PlayerPosition(double d, double d1, double d2, double d3, bool flag);

    int getPacketId() const override
    {
        return 11;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    int getPacketSize() override;
};

} // namespace RevisionEngine