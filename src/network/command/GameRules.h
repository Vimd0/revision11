#pragma once

#include <map>
#include <string>
#include <vector>

namespace RevisionEngine
{

namespace nbt
{
class NBTTagCompound;
}

// Stores world game rules and converts them to and from NBT.
class GameRules
{
public:
    GameRules();

    void addGameRule(const std::string& name, const std::string& value);
    void setOrCreateGameRule(const std::string& name, const std::string& value);

    std::string getGameRuleStringValue(const std::string& name) const;
    bool getGameRuleBooleanValue(const std::string& name) const;

    std::vector<std::string> getRules() const;
    bool hasRule(const std::string& name) const;

    nbt::NBTTagCompound* writeGameRulesToNBT() const;
    void readGameRulesFromNBT(const nbt::NBTTagCompound* tag);

private:
    std::map<std::string, std::string> gameRules;
};

} // namespace RevisionEngine
