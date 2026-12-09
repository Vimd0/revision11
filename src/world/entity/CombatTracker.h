#pragma once

#include <string>
#include <vector>

namespace RevisionEngine
{

class CombatEntry;
class DamageSource;
class EntityLiving;

// Collects recent hits and derives the death message.
class CombatTracker
{
public:
    explicit CombatTracker(EntityLiving* fighter);
    ~CombatTracker();

    void updateFallLocation();
    void recordDamage(DamageSource* source, int healthBefore, int damageAmount);
    std::string getDeathMessage();
    EntityLiving* getBestAttacker();

private:
    CombatEntry* getBestFall();
    static std::string getFallLocationName(CombatEntry* entry);
    void clearFallLocation();
    void pruneOldEntries();

    EntityLiving* fighter;
    std::vector<CombatEntry*> entries;
    int lastDamageTime;
    bool inCombat;
    bool tookDamage;
    std::string fallLocation;
};

} // namespace RevisionEngine
