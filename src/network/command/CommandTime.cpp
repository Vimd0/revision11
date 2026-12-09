#include "network/command/CommandTime.h"

#include "client/Minecraft.h"
#include "network/command/CommandException.h"
#include "world/level/World.h"

namespace RevisionEngine
{

std::string CommandTime::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.time.usage");
}

int CommandTime::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() > 1)
    {
        if (args[0] == "set")
        {
            int time;
            if (args[1] == "day")
            {
                time = 0;
            }
            else if (args[1] == "night")
            {
                time = 12500;
            }
            else
            {
                time = parseIntWithMin(isender, args[1], 0);
            }
            setTime(isender, time);
            notifyAdmins(isender, "commands.time.set", { std::to_string(time) });
            return 1;
        }

        if (args[0] == "add")
        {
            int amount = parseIntWithMin(isender, args[1], 0);
            addTime(isender, amount);
            notifyAdmins(isender, "commands.time.added", { std::to_string(amount) });
            return 1;
        }
    }

    throw WrongUsageException("commands.time.usage");
}

std::vector<std::string> CommandTime::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        return getListOfStringsMatchingLastWord(args, { "set", "add" });
    }
    if (args.size() == 2 && args[0] == "set")
    {
        return getListOfStringsMatchingLastWord(args, { "day", "night" });
    }
    return {};
}

void CommandTime::setTime(ICommandSender*, int time)
{
    if (client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->theWorld != nullptr)
    {
        client::Minecraft::theMinecraft->theWorld->setWorldTime(time);
    }
}

void CommandTime::addTime(ICommandSender*, int amount)
{
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->theWorld != nullptr)
    {
        mc->theWorld->setWorldTime(mc->theWorld->getWorldTime() + amount);
    }
}

} // namespace RevisionEngine
