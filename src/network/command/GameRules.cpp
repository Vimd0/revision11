#include "network/command/GameRules.h"

#include "nbt/NBTTagCompound.h"

#include <algorithm>

namespace RevisionEngine
{

GameRules::GameRules()
{
    // Defaults mirror GameRules()
    addGameRule("doFireTick", "true");
    addGameRule("mobGriefing", "true");
    addGameRule("keepInventory", "false");
    addGameRule("doMobSpawning", "true");
    addGameRule("doMobLoot", "true");
    addGameRule("doTileDrops", "true");
    addGameRule("doDaylightCycle", "true");
}

void GameRules::addGameRule(const std::string& name, const std::string& value)
{
    gameRules[name] = value;
}

void GameRules::setOrCreateGameRule(const std::string& name, const std::string& value)
{
    gameRules[name] = value;
}

std::string GameRules::getGameRuleStringValue(const std::string& name) const
{
    auto it = gameRules.find(name);
    return it != gameRules.end() ? it->second : std::string();
}

bool GameRules::getGameRuleBooleanValue(const std::string& name) const
{
    auto it = gameRules.find(name);
    return it != gameRules.end() && it->second == "true";
}

std::vector<std::string> GameRules::getRules() const
{
    std::vector<std::string> names;
    names.reserve(gameRules.size());
    for (const auto& entry : gameRules)
    {
        names.push_back(entry.first);
    }
    return names; // std::map iterates in key order, matching Java's TreeMap.
}

bool GameRules::hasRule(const std::string& name) const
{
    return gameRules.find(name) != gameRules.end();
}

nbt::NBTTagCompound* GameRules::writeGameRulesToNBT() const
{
    auto* tag = new nbt::NBTTagCompound("GameRules");
    for (const auto& entry : gameRules)
    {
        tag->setString(entry.first, entry.second);
    }
    return tag;
}

void GameRules::readGameRulesFromNBT(const nbt::NBTTagCompound* tag)
{
    if (tag == nullptr)
    {
        return;
    }
    for (const nbt::NBTBase* entry : tag->getTags())
    {
        if (entry != nullptr)
        {
            setOrCreateGameRule(entry->getKey(), tag->getString(entry->getKey()));
        }
    }
}

} // namespace RevisionEngine
