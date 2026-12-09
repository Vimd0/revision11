#include "network/command/PlayerSelector.h"

#include "network/command/CommandBase.h"
#include "client/Minecraft.h"
#include "world/entity/player/EntityOtherPlayerMP.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "server/LanServerManager.h"
#include "network/NetServerHandler.h"
#include "util/Random.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>

namespace RevisionEngine
{

namespace
{

bool ieq(const std::string& a, const std::string& b)
{
    if (a.size() != b.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); i++)
    {
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
        {
            return false;
        }
    }
    return true;
}

bool contains(std::vector<EntityPlayer*>& v, EntityPlayer* p)
{
    return std::find(v.begin(), v.end(), p) != v.end();
}

bool isWordChar(char c)
{
    const unsigned char uc = static_cast<unsigned char>(c);
    return std::isalnum(uc) || c == '_' ||
        static_cast<unsigned char>(c) >= 0x80; // Java \w with UNICODE_CHARACTER_CLASS
}

void shuffleHash(std::vector<EntityPlayer*>& v)
{
    const std::int64_t nowMs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    util::Random random(nowMs);
    for (std::size_t i = v.size(); i > 1; i--)
    {
        const std::size_t j = static_cast<std::size_t>(random.nextInt(static_cast<int>(i)));
        std::swap(v[i - 1], v[j]);
    }
}

} // namespace

bool PlayerSelector::matchType(const std::string& token, std::string* type, std::string* argString)
{
    // Java: ^@([parf])(?:\[([\w=,!-]*)\])?$
    if (token.size() < 2 || token[0] != '@')
    {
        return false;
    }
    const char t = token[1];
    if (t != 'p' && t != 'a' && t != 'r' && t != 'f')
    {
        return false;
    }
    if (token.size() == 2)
    {
        if (type != nullptr)
        {
            type->assign(1, t);
        }
        if (argString != nullptr)
        {
            argString->clear();
        }
        return true;
    }
    if (token[2] != '[' || token.back() != ']')
    {
        return false;
    }
    for (std::size_t i = 3; i + 1 < token.size(); i++)
    {
        const char c = token[i];
        if (!(isWordChar(c) || c == '=' || c == ',' || c == '!' || c == '-'))
        {
            return false;
        }
    }
    if (type != nullptr)
    {
        type->assign(1, t);
    }
    if (argString != nullptr)
    {
        argString->assign(token, 3, token.size() - 4);
    }
    return true;
}

std::map<std::string, std::string> PlayerSelector::parseArguments(const std::string& argString)
{
    std::map<std::string, std::string> map;
    if (argString.empty())
    {
        return map;
    }

    // Java intListPattern: \G([-!]\w*)(?:$|,) — leading comma-separated plain
    // words map positionally to x/y/z/r.
    static const char* positional[4] = { "x", "y", "z", "r" };
    std::size_t i = 0;
    for (int slot = 0; slot < 4 && i < argString.size(); slot++)
    {
        const std::size_t comma = argString.find(',', i);
        const std::string word = argString.substr(i, comma == std::string::npos ? std::string::npos : comma - i);
        bool plain = !word.empty();
        for (char c : word)
        {
            if (!isWordChar(c))
            {
                plain = false;
                break;
            }
        }
        if (!plain)
        {
            break;
        }
        map[positional[slot]] = word;
        if (comma == std::string::npos)
        {
            i = argString.size();
            break;
        }
        i = comma + 1;
    }

    // Java keyValueListPattern: (\w+)=([-!]\w*) over the remainder.
    while (i < argString.size())
    {
        const std::size_t comma = argString.find(',', i);
        const std::string pair = argString.substr(i, comma == std::string::npos ? std::string::npos : comma - i);
        if (!pair.empty())
        {
            const std::size_t eq = pair.find('=');
            if (eq != std::string::npos)
            {
                map[pair.substr(0, eq)] = pair.substr(eq + 1);
            }
        }
        if (comma == std::string::npos)
        {
            break;
        }
        i = comma + 1;
    }
    return map;
}

int PlayerSelector::intOrDefault(const std::string& s, int fallback)
{
    if (s.empty())
    {
        return fallback;
    }
    char* end = nullptr;
    const long value = std::strtol(s.c_str(), &end, 10);
    if (end == s.c_str())
    {
        return fallback;
    }
    return static_cast<int>(value);
}

int PlayerSelector::getDefaultCount(const std::string& type)
{
    return type == "a" ? 0 : 1;
}

std::vector<EntityPlayer*> PlayerSelector::filterPlayers(const ChunkCoordinates* origin, int minRange, int maxRange, int count, int gameType, int minLevel, int maxLevel, const std::string& name, const std::string& type)
{
    std::vector<EntityPlayer*> players;

    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr || mc->theWorld == nullptr)
    {
        return players;
    }
    if (mc->thePlayer != nullptr && !mc->thePlayer->isDead)
    {
        players.push_back(mc->thePlayer);
    }
    if (mc->getLanServer() != nullptr && mc->getLanServer()->isRunning())
    {
        mc->getLanServer()->forEachHandler([&players](NetServerHandler* handler)
            {
                if (handler->isInWorld())
                {
                    // Clients sync as EntityOtherPlayerMP on the host; each tracks one connected player.
                    EntityOtherPlayerMP* other = handler->getPlayerEntity();
                    if (other != nullptr && !contains(players, other))
                    {
                        players.push_back(other);
                    }
                }
            }
        );
    }

    const bool negativeCount = count < 0;
    const int minRangeSq = minRange * minRange;
    const int maxRangeSq = maxRange * maxRange;
    count = std::abs(count);

    std::vector<std::pair<double, EntityPlayer*>> matched;
    for (EntityPlayer* player : players)
    {
        if (!name.empty())
        {
            const bool negated = name[0] == '!';
            const std::string bare = negated ? name.substr(1) : name;
            if (negated == ieq(bare, player->username))
            {
                continue;
            }
        }

        if (origin != nullptr && (minRange > 0 || maxRange > 0))
        {
            const double dx = static_cast<double>(player->posX) - origin->posX;
            const double dy = static_cast<double>(player->posY) - origin->posY;
            const double dz = static_cast<double>(player->posZ) - origin->posZ;
            const double distSq = dx * dx + dy * dy + dz * dz;
            if ((minRange > 0 && distSq < static_cast<double>(minRangeSq)) ||
                (maxRange > 0 && distSq > static_cast<double>(maxRangeSq)))
            {
                continue;
            }
        }

        if (gameType >= 0)
        {
            const bool creative = player->capabilities != nullptr && player->capabilities->disableDamage;
            const int playerGameType = creative ? 1 : 0;
            if (gameType != playerGameType)
            {
                continue;
            }
        }

        if ((minLevel > 0 && player->playerLevel < minLevel) || player->playerLevel > maxLevel)
        {
            continue;
        }

        const double dx = origin != nullptr ? static_cast<double>(player->posX) - origin->posX : 0.0;
        const double dy = origin != nullptr ? static_cast<double>(player->posY) - origin->posY : 0.0;
        const double dz = origin != nullptr ? static_cast<double>(player->posZ) - origin->posZ : 0.0;
        matched.emplace_back(dx * dx + dy * dy + dz * dz, player);
    }

    if (origin != nullptr)
    {
        std::sort(matched.begin(), matched.end(),
            [](const std::pair<double, EntityPlayer*>& a, const std::pair<double, EntityPlayer*>& b)
            {
                return a.first < b.first;
            }
        );
    }

    if (negativeCount)
    {
        std::reverse(matched.begin(), matched.end());
    }

    if (count > 0)
    {
        if (static_cast<int>(matched.size()) > count)
        {
            matched.resize(static_cast<std::size_t>(count));
        }
    }

    std::vector<EntityPlayer*> result;
    result.reserve(matched.size());
    for (const auto& entry : matched)
    {
        result.push_back(entry.second);
    }

    if (type == "r" && !result.empty())
    {
        shuffleHash(result);
    }
    return result;
}

EntityPlayer* PlayerSelector::matchOnePlayer(ICommandSender* isender, const std::string& token)
{
    std::vector<EntityPlayer*> players = matchPlayers(isender, token);
    return players.size() == 1 ? players[0] : nullptr;
}

std::string PlayerSelector::matchPlayersAsString(ICommandSender* isender, const std::string& token)
{
    std::vector<EntityPlayer*> players = matchPlayers(isender, token);
    if (players.empty())
    {
        return std::string();
    }
    std::vector<std::string> names;
    names.reserve(players.size());
    for (EntityPlayer* player : players)
    {
        names.push_back(player->username);
    }
    std::string joined;
    for (std::size_t i = 0; i < names.size(); i++)
    {
        if (i > 0)
        {
            joined += i == names.size() - 1 ? " and " : ", ";
        }
        joined += names[i];
    }
    return joined;
}

bool PlayerSelector::matchesMultiplePlayers(const std::string& token)
{
    std::string type;
    std::string argString;
    if (!matchType(token, &type, &argString))
    {
        return false;
    }
    const std::map<std::string, std::string> args = parseArguments(argString);
    int count = getDefaultCount(type);
    const auto it = args.find("c");
    if (it != args.end())
    {
        count = intOrDefault(it->second, count);
    }
    return count != 1;
}

bool PlayerSelector::hasArguments(const std::string& token)
{
    std::string type;
    std::string argString;
    return matchType(token, &type, &argString);
}

std::vector<EntityPlayer*> PlayerSelector::matchPlayers(ICommandSender* isender, const std::string& token)
{
    std::string type;
    std::string argString;
    if (!matchType(token, &type, &argString))
    {
        return {};
    }

    const std::map<std::string, std::string> args = parseArguments(argString);

    int minRange = 0;
    int maxRange = 0;
    int minLevel = 0;
    int maxLevel = 2147483647;
    int count = getDefaultCount(type);
    int gameType = -1; // 1.5.2 EnumGameType.NOT_SET
    std::string name;
    ChunkCoordinates origin = isender->getPlayerCoordinates();

    const auto setInt = [&args](const char* key, int& target)
    {
        const auto it = args.find(key);
        if (it != args.end())
        {
            target = intOrDefault(it->second, target);
        }
    };

    setInt("rm", minRange);
    setInt("r", maxRange);
    setInt("lm", minLevel);
    setInt("l", maxLevel);
    setInt("x", origin.posX);
    setInt("y", origin.posY);
    setInt("z", origin.posZ);
    setInt("m", gameType);
    setInt("c", count);

    const auto nameIt = args.find("name");
    if (nameIt != args.end())
    {
        name = nameIt->second;
    }

    if (type != "p" && type != "a")
    {
        if (type != "r")
        {
            return {};
        }
        std::vector<EntityPlayer*> players =
            filterPlayers(&origin, minRange, maxRange, 0, gameType, minLevel, maxLevel, name, type);
        if (static_cast<int>(players.size()) > count)
        {
            players.resize(static_cast<std::size_t>(count < 0 ? 0 : count));
        }
        return players;
    }

    return filterPlayers(&origin, minRange, maxRange, count, gameType, minLevel, maxLevel, name, type);
}

} // namespace RevisionEngine
