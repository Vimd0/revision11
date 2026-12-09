#include "client/map/MapData.h"

#include "nbt/NBTTagCompound.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityItemFrame.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "client/map/MapCoord.h"
#include "client/map/MapInfo.h"

namespace RevisionEngine
{

namespace
{
const int kPlayerPointerIcons[] = {0, 1, 2, 3, 8, 9, 10, 11};
} // namespace

MapData::MapData(const std::string& s) : WorldSavedData(s), xCenter(0), zCenter(0), dimension(0), scale(0), colors{}, field_28175_g(0)
{
}

void MapData::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    dimension = nbttagcompound->getByte("dimension");
    xCenter = nbttagcompound->getInteger("xCenter");
    zCenter = nbttagcompound->getInteger("zCenter");
    scale = nbttagcompound->getByte("scale");
    if (scale < 0)
    {
        scale = 0;
    }
    if (scale > 4)
    {
        scale = 4;
    }
    std::int16_t word0 = nbttagcompound->getShort("width");
    std::int16_t word1 = nbttagcompound->getShort("height");
    if (word0 == 128 && word1 == 128)
    {
        std::vector<std::uint8_t> abyte = nbttagcompound->getByteArray("colors");
        for (std::size_t idx = 0; idx < 16384 && idx < abyte.size(); idx++)
        {
            colors[idx] = static_cast<std::int8_t>(abyte[idx]);
        }
    }
    else
    {
        std::vector<std::uint8_t> abyte0 = nbttagcompound->getByteArray("colors");
        colors.fill(0);
        int i = (128 - word0) / 2;
        int j = (128 - word1) / 2;
        for (int k = 0; k < word1; k++)
        {
            int l = k + j;
            if (l < 0 && l >= 128)
            {
                continue;
            }
            for (int i1 = 0; i1 < word0; i1++)
            {
                int j1 = i1 + i;
                if (j1 >= 0 || j1 < 128)
                {
                    std::size_t src = static_cast<std::size_t>(i1) + static_cast<std::size_t>(k) * static_cast<std::size_t>(word0);
                    colors[static_cast<std::size_t>(j1) + static_cast<std::size_t>(l) * 128] = static_cast<std::int8_t>(src < abyte0.size() ? abyte0[src] : 0);
                }
            }
        }
    }
}

void MapData::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setByte("dimension", dimension);
    nbttagcompound->setInteger("xCenter", xCenter);
    nbttagcompound->setInteger("zCenter", zCenter);
    nbttagcompound->setByte("scale", scale);
    nbttagcompound->setShort("width", 128);
    nbttagcompound->setShort("height", 128);
    std::vector<std::uint8_t> abyte;
    abyte.reserve(16384);
    for (std::int8_t c : colors)
    {
        abyte.push_back(static_cast<std::uint8_t>(c));
    }
    nbttagcompound->setByteArray("colors", std::move(abyte));
}

int MapData::nextPointerIcon() const
{
    for (const int candidate : kPlayerPointerIcons)
    {
        bool taken = false;
        for (const MapInfo* mapinfo : field_28174_h)
        {
            if (mapinfo->pointerIcon == candidate)
            {
                taken = true;
                break;
            }
        }
        if (!taken)
        {
            return candidate;
        }
    }
    // More players than arrow colours: everyone else shares the first arrow.
    return kPlayerPointerIcons[0];
}

void MapData::func_28169_a(EntityPlayer* entityplayer, ItemStack* itemstack)
{
    if (field_28172_j.find(entityplayer) == field_28172_j.end())
    {
        MapInfo* mapinfo = new MapInfo(this, entityplayer, nextPointerIcon());
        field_28172_j[entityplayer] = mapinfo;
        field_28174_h.push_back(mapinfo);
    }
    playersVisibleOnMap.clear();
    for (std::size_t i = 0; i < field_28174_h.size(); i++)
    {
        MapInfo* mapinfo1 = field_28174_h[i];
        if (mapinfo1->entityplayerObj->isDead || (!mapinfo1->entityplayerObj->inventory->hasItemStack(itemstack) && !itemstack->isOnItemFrame()))
        {
            field_28172_j.erase(mapinfo1->entityplayerObj);
            field_28174_h.erase(field_28174_h.begin() + static_cast<std::ptrdiff_t>(i));
            continue;
        }
        float f = (float)(mapinfo1->entityplayerObj->posX - (double)xCenter) / (float)(1 << scale);
        float f1 = (float)(mapinfo1->entityplayerObj->posZ - (double)zCenter) / (float)(1 << scale);
        int j = 64;
        int k = 64;
        if (f < (float)(-j) || f1 < (float)(-k) || f > (float)j || f1 > (float)k)
        {
            continue;
        }
        std::int8_t byte0 = static_cast<std::int8_t>(mapinfo1->pointerIcon);
        std::int8_t byte1 = static_cast<std::int8_t>((int)((double)(f * 2.0f) + 0.5));
        std::int8_t byte2 = static_cast<std::int8_t>((int)((double)(f1 * 2.0f) + 0.5));
        std::int8_t byte3 = static_cast<std::int8_t>((int)((double)((entityplayer->rotationYaw * 16.0f) / 360.0f) + 0.5));
        if (dimension < 0)
        {
            int l = field_28175_g / 10;
            byte3 = static_cast<std::int8_t>(((l * l * 0x209a771 + l * 121) >> 15) & 0xf);
        }
        if (mapinfo1->entityplayerObj->dimension == dimension && !itemstack->isOnItemFrame())
        {
            playersVisibleOnMap.push_back(new MapCoord(this, byte0, byte1, byte2, byte3));
        }
    }
    EntityItemFrame* entityitemframe = itemstack->getItemFrame();
    if (entityitemframe != nullptr)
    {
        float f2 = (float)(entityitemframe->posX - (double)xCenter) / (float)(1 << scale);
        float f3 = (float)(entityitemframe->posZ - (double)zCenter) / (float)(1 << scale);
        if (f2 >= -63.0f && f3 >= -63.0f && f2 <= 63.0f && f3 <= 63.0f)
        {
            double d1 = static_cast<double>(entityitemframe->getDirection() * 90);
            d1 += d1 < 0.0 ? -8.0 : 8.0;
            playersVisibleOnMap.push_back(new MapCoord(this, 1, static_cast<std::int8_t>((int)(f2 * 2.0f + 0.5)), static_cast<std::int8_t>((int)(f3 * 2.0f + 0.5)), static_cast<std::int8_t>((int)(d1 * 16.0 / 360.0))));
        }
    }
}

void MapData::func_28170_a(int i, int j, int k)
{
    markDirty();
    for (std::size_t l = 0; l < field_28174_h.size(); l++)
    {
        MapInfo* mapinfo = field_28174_h[l];
        if (mapinfo->field_28119_b[i] < 0 || mapinfo->field_28119_b[i] > j)
        {
            mapinfo->field_28119_b[i] = j;
        }
        if (mapinfo->field_28124_c[i] < 0 || mapinfo->field_28124_c[i] < k)
        {
            mapinfo->field_28124_c[i] = k;
        }
    }
}

void MapData::func_28171_a(std::int8_t abyte0[], std::size_t length)
{
    if (length == 0)
    {
        return;
    }
    if (abyte0[0] == 0)
    {
        if (length < 3)
        {
            return;
        }
        const std::size_t i = static_cast<std::size_t>(abyte0[1] & 0xff);
        const std::size_t k = static_cast<std::size_t>(abyte0[2] & 0xff);
        const std::size_t payload = length - 3;
        for (std::size_t l = 0; l < payload; l++)
        {
            const std::size_t index = (l + k) * 128 + i;
            if (index < colors.size())
            {
                colors[index] = abyte0[l + 3];
            }
        }
        markDirty();
    }
    else if (abyte0[0] == 1)
    {
        playersVisibleOnMap.clear();
        const std::size_t count = (length - 1) / 3;
        for (std::size_t j = 0; j < count; j++)
        {
            const std::size_t base = j * 3 + 1;
            if (base + 2 >= length)
            {
                break;
            }
            std::int8_t byte0 = static_cast<std::int8_t>(abyte0[base] % 16);
            std::int8_t byte1 = abyte0[base + 1];
            std::int8_t byte2 = abyte0[base + 2];
            std::int8_t byte3 = static_cast<std::int8_t>(abyte0[base] / 16);
            playersVisibleOnMap.push_back(new MapCoord(this, byte0, byte1, byte2, byte3));
        }
    }
}

} // namespace RevisionEngine

