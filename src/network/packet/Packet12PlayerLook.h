#pragma once

#include "network/packet/Packet10Flying.h"

namespace RevisionEngine
{

// Network packet 12: player look angles only.
class Packet12PlayerLook : public Packet10Flying
{
public:
    Packet12PlayerLook();
    Packet12PlayerLook(float f, float f1, bool flag);

    int getPacketId() const override
    {
        return 12;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    int getPacketSize() override;
};

} // namespace RevisionEngine