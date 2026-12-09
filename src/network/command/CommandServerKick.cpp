#include "network/command/CommandServerKick.h"

#include "client/Minecraft.h"
#include "network/command/CommandException.h"
#include "network/command/CommandHandler.h"
#include "server/LanServerManager.h"
#include "network/NetServerHandler.h"

namespace RevisionEngine
{

std::string CommandServerKick::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.kick.usage");
}

int CommandServerKick::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.empty() || args[0].size() <= 1)
    {
        throw WrongUsageException("commands.kick.usage");
    }

    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr || mc->getLanServer() == nullptr || !mc->getLanServer()->isRunning())
    {
        throw CommandException("commands.generic.player.notFound", { args[0] });
    }

    std::string reason = args.size() >= 2 ? CommandHandler::joinNiceString(std::vector<std::string>(args.begin() + 1, args.end())) : "Kicked by an operator.";

    bool kicked = false;
    mc->getLanServer()->forEachHandler([&](NetServerHandler* handler)
        {
            if (handler->getUsername() == args[0])
            {
                handler->kickPlayerFromServer(reason);
                kicked = true;
            }
        });

    if (!kicked)
    {
        throw CommandException("commands.generic.player.notFound", { args[0] });
    }
    if (args.size() >= 2)
    {
        notifyAdmins(isender, "commands.kick.success.reason", { args[0], reason });
    }
    else
    {
        notifyAdmins(isender, "commands.kick.success", { args[0] });
    }
    return 1;
}

} // namespace RevisionEngine
