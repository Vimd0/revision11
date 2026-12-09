#include "network/packet/Packet39AttachEntity.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet39AttachEntity::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    vehicleEntityId = datainputstream.readInt();
}

void Packet39AttachEntity::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeInt(vehicleEntityId);
}

void Packet39AttachEntity::processPacket(NetHandler* nethandler)
{
    nethandler->handleAttachEntity(this);
}

int Packet39AttachEntity::getPacketSize()
{
    return 8;
}

} // namespace RevisionEngine