#include "world/entity/player/FoodStats.h"

#include "world/entity/DamageSource.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemFood.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "nbt/NBTTagCompound.h"

#include <algorithm>

namespace RevisionEngine
{

FoodStats::FoodStats() : foodLevel(20), foodSaturationLevel(5.0f), foodExhaustionLevel(0.0f), foodTickTimer(0), prevFoodLevel(20)
{
}

void FoodStats::addStats(int i, float f)
{
    if (BetaContent::isCurrentWorldBeta() || PocketContent::isCurrentWorldPocket())
    {
        return;
    }
    foodLevel = std::min(i + foodLevel, 20);
    foodSaturationLevel = std::min(foodSaturationLevel + (float)i * f * 2.0f, static_cast<float>(foodLevel));
}

void FoodStats::addStatsFrom(ItemFood* itemfood)
{
    addStats(itemfood->getHealAmount(), itemfood->getSaturationModifier());
}

void FoodStats::onUpdate(EntityPlayer* entityplayer)
{
    if (entityplayer->worldObj->usesLegacyFeatureRules())
    {
        return;
    }
    int i = entityplayer->worldObj->difficultySetting;
    prevFoodLevel = foodLevel;
    if (foodExhaustionLevel > 4.0f)
    {
        foodExhaustionLevel -= 4.0f;
        if (foodSaturationLevel > 0.0f)
        {
            foodSaturationLevel = std::max(foodSaturationLevel - 1.0f, 0.0f);
        }
        else if (i > 0)
        {
            foodLevel = std::max(foodLevel - 1, 0);
        }
    }
    if (foodLevel >= 18 && entityplayer->shouldHeal())
    {
        foodTickTimer++;
        if (foodTickTimer >= 80)
        {
            entityplayer->heal(1);
            foodTickTimer = 0;
        }
    }
    else if (foodLevel <= 0)
    {
        foodTickTimer++;
        if (foodTickTimer >= 80)
        {
            if (entityplayer->getEntityHealth() > 10 || i >= 3 || entityplayer->getEntityHealth() > 1 && i >= 2)
            {
                entityplayer->attackEntityFrom(DamageSource::starve, 1);
            }
            foodTickTimer = 0;
        }
    }
    else
    {
        foodTickTimer = 0;
    }
}

void FoodStats::readStatsFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    if (nbttagcompound->hasKey("foodLevel"))
    {
        foodLevel = nbttagcompound->getInteger("foodLevel");
        foodTickTimer = nbttagcompound->getInteger("foodTickTimer");
        foodSaturationLevel = nbttagcompound->getFloat("foodSaturationLevel");
        foodExhaustionLevel = nbttagcompound->getFloat("foodExhaustionLevel");
    }
}

void FoodStats::writeStatsToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setInteger("foodLevel", static_cast<std::int32_t>(foodLevel));
    nbttagcompound->setInteger("foodTickTimer", static_cast<std::int32_t>(foodTickTimer));
    nbttagcompound->setFloat("foodSaturationLevel", foodSaturationLevel);
    nbttagcompound->setFloat("foodExhaustionLevel", foodExhaustionLevel);
}

int FoodStats::getFoodLevel() const
{
    return foodLevel;
}

int FoodStats::getPrevFoodLevel() const
{
    return prevFoodLevel;
}

bool FoodStats::needFood() const
{
    return foodLevel < 20;
}

void FoodStats::addExhaustion(float f)
{
    if (BetaContent::isCurrentWorldBeta() || PocketContent::isCurrentWorldPocket())
    {
        return;
    }
    foodExhaustionLevel = std::min(foodExhaustionLevel + f, 40.0f);
}

float FoodStats::getFoodSaturationLevel() const
{
    return foodSaturationLevel;
}

void FoodStats::setFoodLevel(int i)
{
    foodLevel = i;
}

void FoodStats::setFoodSaturationLevel(float f)
{
    foodSaturationLevel = f;
}

} // namespace RevisionEngine
