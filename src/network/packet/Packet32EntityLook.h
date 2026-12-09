#pragma once

#include "network/packet/Packet30Entity.h"

namespace RevisionEngine
{

class Packet32EntityLook : public Packet30Entity
{
public:
    Packet32EntityLook();

    int getPacketId() const override
    {
        return 32;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    int getPacketSize() override;
};

} // namespace RevisionEngine