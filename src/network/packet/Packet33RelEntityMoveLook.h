#pragma once

#include "network/packet/Packet30Entity.h"

namespace RevisionEngine
{

class Packet33RelEntityMoveLook : public Packet30Entity
{
public:
    Packet33RelEntityMoveLook();

    int getPacketId() const override
    {
        return 33;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    int getPacketSize() override;
};

} // namespace RevisionEngine