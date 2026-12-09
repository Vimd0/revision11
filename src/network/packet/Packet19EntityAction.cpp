#include "network/packet/Packet19EntityAction.h"

#include "world/entity/Entity.h"
#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet19EntityAction::Packet19EntityAction(Entity* entity, int i) : entityId(0), state(i)
{
    if (entity != nullptr)
    {
        entityId = entity->entityId;
    }
}

void Packet19EntityAction::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    state = datainputstream.readByte();
}

void Packet19EntityAction::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeByte(state);
}

void Packet19EntityAction::processPacket(NetHandler* nethandler)
{
    nethandler->handleEntityAction(this);
}

int Packet19EntityAction::getPacketSize()
{
    return 5;
}

} // namespace RevisionEngine