#include "world/MapData.h"

#include "nbt/NBTTagCompound.h"
#include "entity/Entity.h"
#include "entity/EntityPlayer.h"
#include "inventory/InventoryPlayer.h"
#include "item/ItemStack.h"
#include "world/MapCoord.h"
#include "world/MapInfo.h"

namespace RevisionEngine
{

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

void MapData::func_28169_a(EntityPlayer* entityplayer, ItemStack* itemstack)
{
    if (field_28172_j.find(entityplayer) == field_28172_j.end())
    {
        MapInfo* mapinfo = new MapInfo(this, entityplayer);
        field_28172_j[entityplayer] = mapinfo;
        field_28174_h.push_back(mapinfo);
    }
    playersVisibleOnMap.clear();
    for (std::size_t i = 0; i < field_28174_h.size(); i++)
    {
        MapInfo* mapinfo1 = field_28174_h[i];
        if (mapinfo1->entityplayerObj->isDead || !mapinfo1->entityplayerObj->inventory->hasItemStack(itemstack))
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
        std::int8_t byte0 = 0;
        std::int8_t byte1 = static_cast<std::int8_t>((int)((double)(f * 2.0f) + 0.5));
        std::int8_t byte2 = static_cast<std::int8_t>((int)((double)(f1 * 2.0f) + 0.5));
        std::int8_t byte3 = static_cast<std::int8_t>((int)((double)((entityplayer->rotationYaw * 16.0f) / 360.0f) + 0.5));
        if (dimension < 0)
        {
            int l = field_28175_g / 10;
            byte3 = static_cast<std::int8_t>(((l * l * 0x209a771 + l * 121) >> 15) & 0xf);
        }
        if (mapinfo1->entityplayerObj->dimension == dimension)
        {
            playersVisibleOnMap.push_back(new MapCoord(this, byte0, byte1, byte2, byte3));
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
    if (abyte0[0] == 0)
    {
        int i = abyte0[1] & 0xff;
        int k = abyte0[2] & 0xff;
        for (std::size_t l = 0; l < length - 3; l++)
        {
            colors[static_cast<std::size_t>(l + k) * 128 + static_cast<std::size_t>(i)] = abyte0[l + 3];
        }
        markDirty();
    }
    else if (abyte0[0] == 1)
    {
        playersVisibleOnMap.clear();
        for (std::size_t j = 0; j < (length - 1) / 3; j++)
        {
            std::int8_t byte0 = static_cast<std::int8_t>(abyte0[j * 3 + 1] % 16);
            std::int8_t byte1 = abyte0[j * 3 + 2];
            std::int8_t byte2 = abyte0[j * 3 + 3];
            std::int8_t byte3 = static_cast<std::int8_t>(abyte0[j * 3 + 1] / 16);
            playersVisibleOnMap.push_back(new MapCoord(this, byte0, byte1, byte2, byte3));
        }
    }
}

} // namespace RevisionEngine

