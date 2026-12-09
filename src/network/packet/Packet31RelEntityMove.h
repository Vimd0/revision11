#pragma once

#include "network/packet/Packet30Entity.h"

namespace RevisionEngine
{

// Network packet 31: relative entity movement.
class Packet31RelEntityMove : public Packet30Entity
{
public:
    Packet31RelEntityMove() = default;

    int getPacketId() const override
    {
        return 31;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    int getPacketSize() override;
};

} // namespace RevisionEngine