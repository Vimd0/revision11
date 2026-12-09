#include "network/command/CommandServerEmote.h"

#include "client/Minecraft.h"
#include "network/command/CommandException.h"
#include "network/command/CommandHandler.h"
#include "server/LanServerManager.h"

namespace RevisionEngine
{

std::string CommandServerSay::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.say.usage");
}

int CommandServerSay::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.empty() || args[0].empty())
    {
        throw WrongUsageException("commands.say.usage");
    }
    client::Minecraft::theMinecraft->broadcastChatMessage("[" + isender->getCommandSenderName() + "] " + CommandHandler::joinNiceString(args));
    return 1;
}

std::vector<std::string> CommandServerSay::addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)isender;
    return CommandBase::getListOfStringsMatchingLastWord(args, CommandServerEmote::gatherConnectedPlayerNames());
}

} // namespace RevisionEngine
