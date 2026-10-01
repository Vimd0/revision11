#include "network/Packet.h"

#include "item/Item.h"
#include "item/ItemStack.h"
#include "nbt/CompressedStreamTools.h"
#include "nbt/NBTTagCompound.h"
#include "network/Packet0KeepAlive.h"
#include "network/Packet1Login.h"
#include "network/Packet2Handshake.h"
#include "network/Packet3Chat.h"
#include "network/Packet4UpdateTime.h"
#include "network/Packet5PlayerInventory.h"
#include "network/Packet6SpawnPosition.h"
#include "network/Packet7UseEntity.h"
#include "network/Packet8UpdateHealth.h"
#include "network/Packet9Respawn.h"
#include "network/Packet10Flying.h"
#include "network/Packet11PlayerPosition.h"
#include "network/Packet12PlayerLook.h"
#include "network/Packet13PlayerLookMove.h"
#include "network/Packet14BlockDig.h"
#include "network/Packet15Place.h"
#include "network/Packet16BlockItemSwitch.h"
#include "network/Packet17Sleep.h"
#include "network/Packet18Animation.h"
#include "network/Packet19EntityAction.h"
#include "network/Packet20NamedEntitySpawn.h"
#include "network/Packet21PickupSpawn.h"
#include "network/Packet22Collect.h"
#include "network/Packet23VehicleSpawn.h"
#include "network/Packet24MobSpawn.h"
#include "network/Packet25EntityPainting.h"
#include "network/Packet26EntityExpOrb.h"
#include "network/Packet28EntityVelocity.h"
#include "network/Packet29DestroyEntity.h"
#include "network/Packet30Entity.h"
#include "network/Packet31RelEntityMove.h"
#include "network/Packet32EntityLook.h"
#include "network/Packet33RelEntityMoveLook.h"
#include "network/Packet34EntityTeleport.h"
#include "network/Packet38EntityStatus.h"
#include "network/Packet39AttachEntity.h"
#include "network/Packet40EntityMetadata.h"
#include "network/Packet41EntityEffect.h"
#include "network/Packet42RemoveEntityEffect.h"
#include "network/Packet43Experience.h"
#include "network/Packet50PreChunk.h"
#include "network/Packet51MapChunk.h"
#include "network/Packet52MultiBlockChange.h"
#include "network/Packet53BlockChange.h"
#include "network/Packet54PlayNoteBlock.h"
#include "network/Packet60Explosion.h"
#include "network/Packet61DoorChange.h"
#include "network/Packet70Bed.h"
#include "network/Packet71Weather.h"
#include "network/Packet100OpenWindow.h"
#include "network/Packet101CloseWindow.h"
#include "network/Packet102WindowClick.h"
#include "network/Packet103SetSlot.h"
#include "network/Packet104WindowItems.h"
#include "network/Packet105UpdateProgressbar.h"
#include "network/Packet106Transaction.h"
#include "network/Packet107CreativeSetSlot.h"
#include "network/Packet108EnchantItem.h"
#include "network/Packet130UpdateSign.h"
#include "network/Packet131MapData.h"
#include "network/Packet200Statistic.h"
#include "network/Packet201PlayerInfo.h"
#include "network/Packet250CustomPayload.h"
#include "network/Packet254ServerPing.h"
#include "network/Packet255KickDisconnect.h"
#include "common/PacketCount.h"

#include <stdexcept>

namespace RevisionEngine
{

namespace
{

struct PacketMapping
{
    int id;
    bool client;
    bool server;
};

const PacketMapping kPacketMappings[] = {
    {0, true, true},    {1, true, true},   {2, true, true},    {3, true, true},
    {4, true, false},   {5, true, false},  {6, true, false},   {7, false, true},
    {8, true, false},   {9, true, true},   {10, true, true},   {11, true, true},
    {12, true, true},   {13, true, true},  {14, false, true},  {15, false, true},
    {16, false, true},  {17, true, false}, {18, true, true},   {19, false, true},
    {20, true, false},  {21, true, false}, {22, true, false},  {23, true, false},
    {24, true, false},  {25, true, false}, {26, true, false},  {28, true, false},
    {29, true, false},  {30, true, false}, {31, true, false},  {32, true, false},
    {33, true, false},  {34, true, false}, {38, true, false},  {39, true, false},
    {40, true, false},  {41, true, false}, {42, true, false},  {43, true, false},
    {50, true, false},  {51, true, false}, {52, true, false},  {53, true, false},
    {54, true, false},  {60, true, false}, {61, true, false},  {70, true, false},
    {71, true, false},  {100, true, false}, {101, true, true}, {102, false, true},
    {103, true, false}, {104, true, false}, {105, true, false}, {106, true, true},
    {107, true, true},  {108, false, true}, {130, true, true}, {131, true, false},
    {200, true, false}, {201, true, false}, {250, true, true}, {254, false, true},
    {255, true, true},
};

const uint32_t kPacketMappingCount = sizeof(kPacketMappings) / sizeof(kPacketMappings[0]);

} // namespace

Packet::Packet() : creationTimeMillis(currentTimeMillis()), isChunkDataPacket(false)
{
}

Packet* Packet::getNewPacket(int i)
{
    switch (i)
    {
    case 0: return new Packet0KeepAlive();
    case 1: return new Packet1Login();
    case 2: return new Packet2Handshake();
    case 3: return new Packet3Chat();
    case 4: return new Packet4UpdateTime();
    case 5: return new Packet5PlayerInventory();
    case 6: return new Packet6SpawnPosition();
    case 7: return new Packet7UseEntity();
    case 8: return new Packet8UpdateHealth();
    case 9: return new Packet9Respawn();
    case 10: return new Packet10Flying();
    case 11: return new Packet11PlayerPosition();
    case 12: return new Packet12PlayerLook();
    case 13: return new Packet13PlayerLookMove();
    case 14: return new Packet14BlockDig();
    case 15: return new Packet15Place();
    case 16: return new Packet16BlockItemSwitch();
    case 17: return new Packet17Sleep();
    case 18: return new Packet18Animation();
    case 19: return new Packet19EntityAction();
    case 20: return new Packet20NamedEntitySpawn();
    case 21: return new Packet21PickupSpawn();
    case 22: return new Packet22Collect();
    case 23: return new Packet23VehicleSpawn();
    case 24: return new Packet24MobSpawn();
    case 25: return new Packet25EntityPainting();
    case 26: return new Packet26EntityExpOrb();
    case 28: return new Packet28EntityVelocity();
    case 29: return new Packet29DestroyEntity();
    case 30: return new Packet30Entity();
    case 31: return new Packet31RelEntityMove();
    case 32: return new Packet32EntityLook();
    case 33: return new Packet33RelEntityMoveLook();
    case 34: return new Packet34EntityTeleport();
    case 38: return new Packet38EntityStatus();
    case 39: return new Packet39AttachEntity();
    case 40: return new Packet40EntityMetadata();
    case 41: return new Packet41EntityEffect();
    case 42: return new Packet42RemoveEntityEffect();
    case 43: return new Packet43Experience();
    case 50: return new Packet50PreChunk();
    case 51: return new Packet51MapChunk();
    case 52: return new Packet52MultiBlockChange();
    case 53: return new Packet53BlockChange();
    case 54: return new Packet54PlayNoteBlock();
    case 60: return new Packet60Explosion();
    case 61: return new Packet61DoorChange();
    case 70: return new Packet70Bed();
    case 71: return new Packet71Weather();
    case 100: return new Packet100OpenWindow();
    case 101: return new Packet101CloseWindow();
    case 102: return new Packet102WindowClick();
    case 103: return new Packet103SetSlot();
    case 104: return new Packet104WindowItems();
    case 105: return new Packet105UpdateProgressbar();
    case 106: return new Packet106Transaction();
    case 107: return new Packet107CreativeSetSlot();
    case 108: return new Packet108EnchantItem();
    case 130: return new Packet130UpdateSign();
    case 131: return new Packet131MapData();
    case 200: return new Packet200Statistic();
    case 201: return new Packet201PlayerInfo();
    case 250: return new Packet250CustomPayload();
    case 254: return new Packet254ServerPing();
    case 255: return new Packet255KickDisconnect();
    default: return nullptr;
    }
}

Packet* Packet::readPacket(DataInputBuffer& datainputstream, bool flag)
{
    Packet* packet = nullptr;
    int i = -1;
    try
    {
        i = datainputstream.readByteOrEof();
        if (i == -1)
        {
            return nullptr;
        }
        if (!isPacketAllowed(i, flag))
        {
            throw std::runtime_error("Bad packet id " + std::to_string(i));
        }
        packet = getNewPacket(i);
        if (packet == nullptr)
        {
            throw std::runtime_error("Bad packet id " + std::to_string(i));
        }
        packet->readPacketData(datainputstream);
    }
    catch (const EndOfStreamError&)
    {
        delete packet;
        return nullptr;
    }
    PacketCount::countPacket(i, packet->getPacketSize());
    return packet;
}

void Packet::writePacket(Packet* packet, DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(packet->getPacketId());
    packet->writePacketData(dataoutputstream);
}

void Packet::writeString(const std::string& s, DataOutputBuffer& dataoutputstream)
{
    std::size_t length = 0;
    for (std::size_t i = 0; i < s.size();)
    {
        const unsigned char c = static_cast<unsigned char>(s[i]);
        std::size_t unit = 1;
        std::uint32_t codepoint = 0;
        if (c < 0x80)
        {
            codepoint = c;
        }
        else if ((c & 0xe0) == 0xc0)
        {
            if (i + 1 >= s.size())
            {
                throw std::runtime_error("String too big");
            }
            codepoint = ((c & 0x1f) << 6) | (static_cast<unsigned char>(s[i + 1]) & 0x3f);
            unit = 2;
        }
        else if ((c & 0xf0) == 0xe0)
        {
            if (i + 2 >= s.size())
            {
                throw std::runtime_error("String too big");
            }
            codepoint = ((c & 0x0f) << 12) | ((static_cast<unsigned char>(s[i + 1]) & 0x3f) << 6) | (static_cast<unsigned char>(s[i + 2]) & 0x3f);
            unit = 3;
        }
        else
        {
            if (i + 3 >= s.size())
            {
                throw std::runtime_error("String too big");
            }
            codepoint = (static_cast<unsigned char>(s[i + 1]) & 0x3f) << 18;
            codepoint |= (static_cast<unsigned char>(s[i + 2]) & 0x3f) << 12;
            codepoint |= (static_cast<unsigned char>(s[i + 3]) & 0x3f) << 6;
            codepoint |= static_cast<unsigned char>(s[i + 3]) & 0x3f;
            unit = 4;
        }
        if (codepoint < 0x10000)
        {
            length += 1;
        }
        else
        {
            length += 2;
        }
        i += unit;
    }
    if (length > 32767)
    {
        throw std::runtime_error("String too big");
    }
    dataoutputstream.writeShort(static_cast<int>(length));
    for (std::size_t i = 0; i < s.size();)
    {
        const unsigned char c = static_cast<unsigned char>(s[i]);
        std::size_t unit;
        std::uint32_t codepoint;
        if (c < 0x80)
        {
            codepoint = c;
            unit = 1;
        }
        else if ((c & 0xe0) == 0xc0)
        {
            codepoint = ((c & 0x1f) << 6) | (static_cast<unsigned char>(s[i + 1]) & 0x3f);
            unit = 2;
        }
        else if ((c & 0xf0) == 0xe0)
        {
            codepoint = ((c & 0x0f) << 12) | ((static_cast<unsigned char>(s[i + 1]) & 0x3f) << 6) | (static_cast<unsigned char>(s[i + 2]) & 0x3f);
            unit = 3;
        }
        else
        {
            codepoint = (static_cast<unsigned char>(s[i + 1]) & 0x3f) << 18;
            codepoint |= (static_cast<unsigned char>(s[i + 2]) & 0x3f) << 12;
            codepoint |= (static_cast<unsigned char>(s[i + 3]) & 0x3f) << 6;
            codepoint |= static_cast<unsigned char>(s[i + 3]) & 0x3f;
            unit = 4;
        }
        if (codepoint < 0x10000)
        {
            dataoutputstream.writeChar(static_cast<std::uint16_t>(codepoint));
        }
        else
        {
            const std::uint32_t v = codepoint - 0x10000;
            dataoutputstream.writeChar(static_cast<std::uint16_t>((v >> 10) + 0xd800));
            dataoutputstream.writeChar(static_cast<std::uint16_t>((v & 0x3ff) + 0xdc00));
        }
        i += unit;
    }
}

std::string Packet::readString(DataInputBuffer& datainputstream, int i)
{
    const int word0 = datainputstream.readShort();
    if (word0 > i)
    {
        throw std::runtime_error("Received string length longer than maximum allowed (" + std::to_string(word0) + " > " + std::to_string(i) + ")");
    }
    if (word0 < 0)
    {
        throw std::runtime_error("Received string length is less than zero! Weird string!");
    }
    std::string out;
    std::string unit;
    for (int j = 0; j < word0; ++j)
    {
        const std::uint16_t codeunit = datainputstream.readChar();
        if (codeunit >= 0xd800 && codeunit < 0xdc00)
        {
            if (j + 1 < word0)
            {
                const std::uint16_t low = datainputstream.readChar();
                ++j;
                const std::uint32_t codepoint = 0x10000 + ((static_cast<std::uint32_t>(codeunit) - 0xd800) << 10) + (static_cast<std::uint32_t>(low) - 0xdc00);
                unit.clear();
                unit.push_back(static_cast<char>(0xf0 | ((codepoint >> 18) & 0x07)));
                unit.push_back(static_cast<char>(0x80 | ((codepoint >> 12) & 0x3f)));
                unit.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3f)));
                unit.push_back(static_cast<char>(0x80 | (codepoint & 0x3f)));
                out += unit;
                continue;
            }
        }
        if (codeunit < 0x80)
        {
            out.push_back(static_cast<char>(codeunit));
        }
        else if (codeunit < 0x800)
        {
            out.push_back(static_cast<char>(0xc0 | ((codeunit >> 6) & 0x1f)));
            out.push_back(static_cast<char>(0x80 | (codeunit & 0x3f)));
        }
        else
        {
            out.push_back(static_cast<char>(0xe0 | ((codeunit >> 12) & 0x0f)));
            out.push_back(static_cast<char>(0x80 | ((codeunit >> 6) & 0x3f)));
            out.push_back(static_cast<char>(0x80 | (codeunit & 0x3f)));
        }
    }
    return out;
}

bool Packet::isPacketAllowed(int i, bool serverHandler)
{
    if (i < 0 || i > 255)
    {
        throw std::runtime_error("Bad packet id " + std::to_string(i));
    }
    static bool initialized = false;
    static bool clientList[256];
    static bool serverList[256];
    if (!initialized)
    {
        for (uint32_t n = 0; n < kPacketMappingCount; ++n)
        {
            clientList[kPacketMappings[n].id] = kPacketMappings[n].client;
            serverList[kPacketMappings[n].id] = kPacketMappings[n].server;
        }
        initialized = true;
    }
    return serverHandler ? serverList[i] : clientList[i];
}

ItemStack* Packet::func_40187_b(DataInputBuffer& datainputstream)
{
    ItemStack* itemstack = nullptr;
    const int word0 = datainputstream.readShort();
    if (word0 >= 0 && word0 < static_cast<int>(Item::itemsList.size()))
    {
        const int byte0 = datainputstream.readByte();
        const int word1 = datainputstream.readShort();
        itemstack = new ItemStack(word0, byte0, word1);
        Item* item = Item::itemsList[static_cast<std::size_t>(word0)];
        if (item != nullptr && (item->isDamageable() || item->func_46056_k()))
        {
            itemstack->stackTagCompound = func_40186_c(datainputstream);
        }
    }
    return itemstack;
}

void Packet::writeItemStack(ItemStack* itemstack, DataOutputBuffer& dataoutputstream)
{
    if (itemstack == nullptr)
    {
        dataoutputstream.writeShort(-1);
    }
    else
    {
        dataoutputstream.writeShort(itemstack->itemID);
        dataoutputstream.writeByte(itemstack->stackSize);
        dataoutputstream.writeShort(itemstack->getItemDamage());
        Item* item = itemstack->getItem();
        if (item != nullptr && (item->isDamageable() || item->func_46056_k()))
        {
            func_40189_a(itemstack->stackTagCompound, dataoutputstream);
        }
    }
}

nbt::NBTTagCompound* Packet::func_40186_c(DataInputBuffer& datainputstream)
{
    const int word0 = datainputstream.readShort();
    if (word0 < 0)
    {
        return nullptr;
    }
    const std::vector<std::uint8_t> bytes = datainputstream.readBytes(static_cast<std::size_t>(word0));
    return nbt::CompressedStreamTools::loadMapFromByteArray(bytes);
}

void Packet::func_40189_a(nbt::NBTTagCompound* nbttagcompound, DataOutputBuffer& dataoutputstream)
{
    if (nbttagcompound == nullptr)
    {
        dataoutputstream.writeShort(-1);
    }
    else
    {
        const std::vector<std::uint8_t> bytes = nbt::CompressedStreamTools::writeMapToByteArray(*nbttagcompound);
        dataoutputstream.writeShort(static_cast<int>(static_cast<std::int16_t>(bytes.size())));
        dataoutputstream.writeBytes(bytes.data(), bytes.size());
    }
}

} // namespace RevisionEngine