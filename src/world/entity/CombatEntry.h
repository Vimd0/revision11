#pragma once

#include <string>

namespace RevisionEngine
{

class DamageSource;
class Entity;

class CombatEntry
{
public:
    CombatEntry(DamageSource* damageSourceIn, int tickIn, int healthBefore, int damageAmount, const std::string& fallLocationIn, float fallDistanceIn);

    DamageSource* getDamageSource() const;
    int getDamageAmount() const;
    int getHealthBefore() const;
    bool isCombatHazard() const;
    std::string getFallLocation() const;
    std::string getAttackerName() const;
    float getFallDistance() const;

private:
    DamageSource* damageSource;
    int tick;
    int healthBefore;
    int damageAmount;
    std::string fallLocation;
    float fallDistance;
};

} // namespace RevisionEngine
