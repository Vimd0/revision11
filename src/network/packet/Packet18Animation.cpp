#include "network/packet/Packet18Animation.h"

#include "world/entity/Entity.h"
#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet18Animation::Packet18Animation(Entity* entity, int i)
{
    entityId = entity->entityId;
    animate = i;
}

void Packet18Animation::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    animate = datainputstream.readByte();
}

void Packet18Animation::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeByte(animate);
}

void Packet18Animation::processPacket(NetHandler* nethandler)
{
    nethandler->handleArmAnimation(this);
}

int Packet18Animation::getPacketSize()
{
    return 5;
}

} // namespace RevisionEngine