#pragma once

#include <cstdint>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class EntityPlayer;
class ItemFood;

// Hunger and saturation, with healing and starving.
class FoodStats
{
public:
    FoodStats();

    void addStats(int i, float f);
    void addStatsFrom(ItemFood* itemfood);
    void onUpdate(EntityPlayer* entityplayer);

    void readStatsFromNBT(nbt::NBTTagCompound* nbttagcompound);
    void writeStatsToNBT(nbt::NBTTagCompound* nbttagcompound);

    int getFoodLevel() const;
    bool needFood() const;
    void addExhaustion(float f);
    float getFoodSaturationLevel() const;
    void setFoodLevel(int i);
    void setFoodSaturationLevel(float f);

private:
    int foodLevel;
    float foodSaturationLevel;
    float foodExhaustionLevel;
    int foodTickTimer;
    int prevFoodLevel;
};

} // namespace RevisionEngine
