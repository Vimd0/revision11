#include "network/packet/Packet21PickupSpawn.h"

#include "world/entity/item/EntityItem.h"
#include "world/item/ItemStack.h"
#include "network/NetHandler.h"
#include "util/MathHelper.h"
using RevisionEngine::util::MathHelper;

namespace RevisionEngine
{

Packet21PickupSpawn::Packet21PickupSpawn(EntityItem* entityitem)
{
    entityId = entityitem->entityId;
    itemID = entityitem->item->itemID;
    count = entityitem->item->stackSize;
    itemDamage = entityitem->item->getItemDamage();
    xPosition = MathHelper::floor_double(entityitem->posX * 32.0);
    yPosition = MathHelper::floor_double(entityitem->posY * 32.0);
    zPosition = MathHelper::floor_double(entityitem->posZ * 32.0);
    rotation = static_cast<std::int8_t>(static_cast<int>(entityitem->motionX * 128.0));
    pitch = static_cast<std::int8_t>(static_cast<int>(entityitem->motionY * 128.0));
    roll = static_cast<std::int8_t>(static_cast<int>(entityitem->motionZ * 128.0));
}

void Packet21PickupSpawn::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    itemID = datainputstream.readShort();
    count = datainputstream.readByte();
    itemDamage = datainputstream.readShort();
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readInt();
    zPosition = datainputstream.readInt();
    rotation = static_cast<std::int8_t>(datainputstream.readByte());
    pitch = static_cast<std::int8_t>(datainputstream.readByte());
    roll = static_cast<std::int8_t>(datainputstream.readByte());
}

void Packet21PickupSpawn::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeShort(itemID);
    dataoutputstream.writeByte(count);
    dataoutputstream.writeShort(itemDamage);
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeInt(yPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeByte(rotation);
    dataoutputstream.writeByte(pitch);
    dataoutputstream.writeByte(roll);
}

void Packet21PickupSpawn::processPacket(NetHandler* nethandler)
{
    nethandler->handlePickupSpawn(this);
}

int Packet21PickupSpawn::getPacketSize()
{
    return 24;
}

} // namespace RevisionEngine
