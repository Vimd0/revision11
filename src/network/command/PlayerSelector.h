#pragma once

#include "network/command/ICommandSender.h"
#include "world/level/chunk/ChunkCoordinates.h"

#include <map>
#include <string>
#include <vector>

namespace RevisionEngine
{

class EntityPlayer;

class PlayerSelector
{
public:
    static std::vector<EntityPlayer*> matchPlayers(ICommandSender* isender, const std::string& token);
    static EntityPlayer* matchOnePlayer(ICommandSender* isender, const std::string& token);
    static std::string matchPlayersAsString(ICommandSender* isender, const std::string& token);
    static bool matchesMultiplePlayers(const std::string& token);
    static bool hasArguments(const std::string& token);

private:
    static bool matchType(const std::string& token, std::string* type, std::string* argString);
    static std::map<std::string, std::string> parseArguments(const std::string& argString);
    static std::vector<EntityPlayer*> filterPlayers(const ChunkCoordinates* origin, int minRange, int maxRange, int count, int gameType, int minLevel, int maxLevel, const std::string& name, const std::string& type);

    static int intOrDefault(const std::string& s, int fallback);
    static int getDefaultCount(const std::string& type);
};

} // namespace RevisionEngine
