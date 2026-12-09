#include "network/packet/Packet20NamedEntitySpawn.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "network/NetHandler.h"
#include "util/MathHelper.h"
using RevisionEngine::util::MathHelper;

namespace RevisionEngine
{

Packet20NamedEntitySpawn::Packet20NamedEntitySpawn(EntityPlayer* entityplayer)
{
    entityId = entityplayer->entityId;
    name = entityplayer->username;
    xPosition = MathHelper::floor_double(entityplayer->posX * 32.0);
    yPosition = MathHelper::floor_double(entityplayer->posY * 32.0);
    zPosition = MathHelper::floor_double(entityplayer->posZ * 32.0);
    rotation = static_cast<std::int8_t>(static_cast<int>((entityplayer->rotationYaw * 256.0f) / 360.0f));
    pitch = static_cast<std::int8_t>(static_cast<int>((entityplayer->rotationPitch * 256.0f) / 360.0f));
    ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
    currentItem = itemstack != nullptr ? itemstack->itemID : 0;
    playerNumber = static_cast<std::int8_t>(entityplayer->getPlayerNumber());
    skinId = static_cast<std::int8_t>(entityplayer->getSkinId());
}

void Packet20NamedEntitySpawn::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    name = readString(datainputstream, 16);
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readInt();
    zPosition = datainputstream.readInt();
    rotation = static_cast<std::int8_t>(datainputstream.readByte());
    pitch = static_cast<std::int8_t>(datainputstream.readByte());
    currentItem = datainputstream.readShort();
    playerNumber = static_cast<std::int8_t>(datainputstream.readByte());
    skinId = static_cast<std::int8_t>(datainputstream.readByte());
}

void Packet20NamedEntitySpawn::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    writeString(name, dataoutputstream);
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeInt(yPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeByte(rotation);
    dataoutputstream.writeByte(pitch);
    dataoutputstream.writeShort(currentItem);
    dataoutputstream.writeByte(playerNumber);
    dataoutputstream.writeByte(skinId);
}

void Packet20NamedEntitySpawn::processPacket(NetHandler* nethandler)
{
    nethandler->handleNamedEntitySpawn(this);
}

int Packet20NamedEntitySpawn::getPacketSize()
{
    return 30;
}

} // namespace RevisionEngine
