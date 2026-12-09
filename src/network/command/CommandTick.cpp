#include "network/command/CommandTick.h"

#include "client/Minecraft.h"
#include "network/command/CommandException.h"
#include "world/level/World.h"

#include <cctype>

namespace RevisionEngine
{

namespace
{

bool equalsIgnoreCase(const std::string& a, const char* b)
{
    std::size_t i = 0;
    for (; i < a.size() && b[i] != '\0'; i++)
    {
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
        {
            return false;
        }
    }
    return i == a.size() && b[i] == '\0';
}

} // namespace

std::string CommandTick::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.tick.usage");
}

int CommandTick::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    World* world = isender != nullptr ? isender->getEntityWorld() : nullptr;
    if (world == nullptr)
    {
        client::Minecraft* mc = client::Minecraft::theMinecraft;
        world = mc != nullptr ? mc->theWorld : nullptr;
    }
    if (world == nullptr)
    {
        return 0;
    }

    bool enable = false;
    if (args.size() == 1 && (equalsIgnoreCase(args[0], "on") || equalsIgnoreCase(args[0], "off")))
    {
        enable = equalsIgnoreCase(args[0], "on");
    }
    else
    {
        throw WrongUsageException("commands.tick.usage");
    }

    if (world->isTickingEnabled() == enable)
    {
        notifyAdmins(isender, enable ? "commands.tick.alreadyOn" : "commands.tick.alreadyOff");
        return 1;
    }

    world->setTickingEnabled(enable);
    notifyAdmins(isender, enable ? "commands.tick.on" : "commands.tick.off");
    return 1;
}

std::vector<std::string> CommandTick::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        return getListOfStringsMatchingLastWord(args, { "on", "off" });
    }
    return {};
}

} // namespace RevisionEngine
