#include "network/command/CommandWeather.h"

#include "network/command/CommandException.h"
#include "client/Minecraft.h"
#include "util/Random.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"

namespace RevisionEngine
{

namespace
{

bool equalsIgnoreCase(const std::string& a, const std::string& b)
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

} // namespace

int CommandWeather::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.empty())
    {
        throw WrongUsageException("commands.weather.usage");
    }

    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr || mc->theWorld == nullptr || mc->theWorld->getWorldInfo() == nullptr)
    {
        return 0;
    }
    WorldInfo* info = mc->theWorld->getWorldInfo();

    int duration = (300 + util::Random().nextInt(600)) * 20;
    if (args.size() >= 2)
    {
        duration = parseIntBounded(isender, args[1], 1, 1000000) * 20;
    }

    info->setRainTime(duration);
    info->setThunderTime(duration);

    if (equalsIgnoreCase(args[0], "clear"))
    {
        info->setIsRaining(false);
        info->setIsThundering(false);
        notifyAdmins(isender, "commands.weather.clear");
    }
    else if (equalsIgnoreCase(args[0], "rain"))
    {
        info->setIsRaining(true);
        info->setIsThundering(false);
        notifyAdmins(isender, "commands.weather.rain");
    }
    else if (equalsIgnoreCase(args[0], "thunder"))
    {
        info->setIsRaining(true);
        info->setIsThundering(true);
        notifyAdmins(isender, "commands.weather.thunder");
    }
    else
    {
        throw WrongUsageException("commands.weather.usage");
    }
    return 1;
}

std::vector<std::string> CommandWeather::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        return getListOfStringsMatchingLastWord(args, { "clear", "rain", "thunder" });
    }
    return {};
}

int CommandToggleDownfall::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)args;
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->theWorld != nullptr && mc->theWorld->getWorldInfo() != nullptr)
    {
        WorldInfo* info = mc->theWorld->getWorldInfo();
        info->setIsRaining(!info->getIsRaining());
        info->setIsThundering(true); // Java toggles rain and forces thundering on
        notifyAdmins(isender, "commands.downfall.success");
    }
    return 1;
}

} // namespace RevisionEngine
