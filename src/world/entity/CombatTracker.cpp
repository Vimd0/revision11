#include "world/entity/CombatTracker.h"

#include "world/level/block/Block.h"
#include "locale/StatCollector.h"
#include "world/entity/CombatEntry.h"
#include "world/entity/DamageSource.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "world/level/World.h"

#include <algorithm>

namespace RevisionEngine
{

CombatTracker::CombatTracker(EntityLiving* fighterIn) : fighter(fighterIn), lastDamageTime(0), inCombat(false), tookDamage(false)
{
}

CombatTracker::~CombatTracker()
{
    // Java lets the GC handle entries; free them explicitly here.
    for (std::size_t i = 0; i < entries.size(); i++)
    {
        delete entries[i];
    }
}

void CombatTracker::updateFallLocation()
{
    clearFallLocation();

    if (fighter->isOnLadder())
    {
        int i = fighter->worldObj->getBlockId(util::MathHelper::floor_double(fighter->posX), util::MathHelper::floor_double(fighter->boundingBox->minY), util::MathHelper::floor_double(fighter->posZ));
        if (i == Block::ladder->blockID)
        {
            fallLocation = "ladder";
        }
        else if (i == Block::vine->blockID)
        {
            fallLocation = "vines";
        }
    }
    else if (fighter->isInWater())
    {
        fallLocation = "water";
    }
}

void CombatTracker::recordDamage(DamageSource* source, int healthBefore, int damageAmount)
{
    pruneOldEntries();
    updateFallLocation();
    entries.push_back(new CombatEntry(source, fighter->ticksExisted, healthBefore, damageAmount, fallLocation, fighter->fallDistance));
    lastDamageTime = fighter->ticksExisted;
    tookDamage = true;
    inCombat = inCombat || entries.back()->isCombatHazard();
}

std::string CombatTracker::getDeathMessage()
{
    if (entries.empty())
    {
        return fighter->getTranslatedEntityName() + " died";
    }

    CombatEntry* bestFall = getBestFall();
    CombatEntry* lastEntry = entries.back();
    std::string message;
    std::string lastAttackerName = lastEntry->getAttackerName();
    Entity* lastAttacker = lastEntry->getDamageSource()->getEntity();

    if (bestFall != nullptr && lastEntry->getDamageSource() == DamageSource::fall)
    {
        std::string fallAttackerName = bestFall->getAttackerName();

        if (bestFall->getDamageSource() != DamageSource::fall &&
            bestFall->getDamageSource() != DamageSource::outOfWorld)
        {
            if (!fallAttackerName.empty() &&
                (lastAttackerName.empty() || fallAttackerName != lastAttackerName))
            {
                Entity* fallAttacker = bestFall->getDamageSource()->getEntity();
                ItemStack* itemstack = dynamic_cast<EntityLiving*>(fallAttacker) != nullptr ? static_cast<EntityLiving*>(fallAttacker)->getHeldItem() : nullptr;

                if (itemstack != nullptr && itemstack->hasDisplayName())
                {
                    message = StatCollector::translateToLocalFormatted("death.fell.assist.item", {fighter->getTranslatedEntityName(), lastAttackerName, itemstack->getItem()->getItemDisplayName(itemstack)});
                }
                else
                {
                    message = StatCollector::translateToLocalFormatted("death.fell.assist", {fighter->getTranslatedEntityName(), fallAttackerName});
                }
            }
            else if (!lastAttackerName.empty())
            {
                ItemStack* itemstack = dynamic_cast<EntityLiving*>(lastAttacker) != nullptr ? static_cast<EntityLiving*>(lastAttacker)->getHeldItem() : nullptr;

                if (itemstack != nullptr && itemstack->hasDisplayName())
                {
                    message = StatCollector::translateToLocalFormatted("death.fell.finish.item", {fighter->getTranslatedEntityName(), lastAttackerName, itemstack->getItem()->getItemDisplayName(itemstack)});
                }
                else
                {
                    message = StatCollector::translateToLocalFormatted("death.fell.finish", {fighter->getTranslatedEntityName(), lastAttackerName});
                }
            }
            else
            {
                message = StatCollector::translateToLocalFormatted("death.fell.killer", {fighter->getTranslatedEntityName()});
            }
        }
        else
        {
            message = StatCollector::translateToLocalFormatted("death.fell.accident." + getFallLocationName(bestFall), {fighter->getTranslatedEntityName()});
        }
    }
    else
    {
        message = lastEntry->getDamageSource()->getDeathMessage(fighter);
    }

    return message;
}

EntityLiving* CombatTracker::getBestAttacker()
{
    EntityLiving* bestLiving = nullptr;
    EntityPlayer* bestPlayer = nullptr;
    int bestLivingAmount = 0;
    int bestPlayerAmount = 0;

    for (std::size_t i = 0; i < entries.size(); i++)
    {
        CombatEntry* entry = entries[i];
        Entity* attacker = entry->getDamageSource()->getEntity();

        if (dynamic_cast<EntityPlayer*>(attacker) != nullptr &&
            (bestPlayer == nullptr || entry->getDamageAmount() > bestPlayerAmount))
        {
            bestPlayerAmount = entry->getDamageAmount();
            bestPlayer = static_cast<EntityPlayer*>(attacker);
        }

        if (dynamic_cast<EntityLiving*>(attacker) != nullptr &&
            (bestLiving == nullptr || entry->getDamageAmount() > bestLivingAmount))
        {
            bestLivingAmount = entry->getDamageAmount();
            bestLiving = static_cast<EntityLiving*>(attacker);
        }
    }

    if (bestPlayer != nullptr && bestPlayerAmount >= bestLivingAmount / 3)
    {
        return bestPlayer;
    }
    return bestLiving;
}

CombatEntry* CombatTracker::getBestFall()
{
    CombatEntry* best = nullptr;
    CombatEntry* previous = nullptr;
    int highestDamage = 0;
    float highestFall = 0.0f;

    for (std::size_t i = 0; i < entries.size(); i++)
    {
        CombatEntry* entry = entries[i];
        CombatEntry* prior = i > 0 ? entries[i - 1] : nullptr;

        if ((entry->getDamageSource() == DamageSource::fall ||
             entry->getDamageSource() == DamageSource::outOfWorld) &&
            entry->getFallDistance() > 0.0f && (best == nullptr || entry->getFallDistance() > highestFall))
        {
            if (i > 0)
            {
                best = prior;
            }
            else
            {
                best = entry;
            }

            highestFall = entry->getFallDistance();
        }

        if (!entry->getFallLocation().empty() &&
            (previous == nullptr || entry->getDamageAmount() > highestDamage))
        {
            highestDamage = entry->getDamageAmount();
            previous = entry;
        }
    }

    if (highestFall > 5.0f && best != nullptr)
    {
        return best;
    }
    if (highestDamage > 5 && previous != nullptr)
    {
        return previous;
    }
    return nullptr;
}

std::string CombatTracker::getFallLocationName(CombatEntry* entry)
{
    return entry->getFallLocation().empty() ? "generic" : entry->getFallLocation();
}

void CombatTracker::clearFallLocation()
{
    fallLocation.clear();
}

void CombatTracker::pruneOldEntries()
{
    int i = inCombat ? 300 : 100;

    if (tookDamage && fighter->ticksExisted - lastDamageTime > i)
    {
        for (std::size_t j = 0; j < entries.size(); j++)
        {
            delete entries[j];
        }
        entries.clear();
        tookDamage = false;
        inCombat = false;
    }
}

} // namespace RevisionEngine
