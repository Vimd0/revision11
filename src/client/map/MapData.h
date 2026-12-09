#pragma once

#include "world/level/storage/WorldSavedData.h"

#include <array>
#include <cstdint>
#include <map>
#include <vector>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;
class MapCoord;
class MapInfo;

// Saved map contents: colors, decorations and their NBT form.
class MapData : public WorldSavedData
{
public:
    int xCenter;
    int zCenter;
    std::int8_t dimension;
    std::int8_t scale;
    std::array<std::int8_t, 16384> colors;
    int field_28175_g;
    std::vector<MapInfo*> field_28174_h;
    std::map<EntityPlayer*, MapInfo*> field_28172_j;
    std::vector<MapCoord*> playersVisibleOnMap;

    explicit MapData(const std::string& s);

    void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;

    void func_28169_a(EntityPlayer* entityplayer, ItemStack* itemstack);
    void func_28170_a(int i, int j, int k);
    void func_28171_a(std::int8_t abyte0[], std::size_t length);

private:
    int nextPointerIcon() const;
};

} // namespace RevisionEngine
