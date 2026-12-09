#include "network/command/CommandHelp.h"

#include "network/command/CommandException.h"
#include "network/command/CommandHandler.h"
#include "network/command/ICommand.h"
#include "network/command/ServerCommandManager.h"
#include "world/entity/player/EntityPlayer.h"

#include <algorithm>

namespace RevisionEngine
{

std::string CommandHelp::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.help.usage");
}

int CommandHelp::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    CommandHandler* manager = ServerCommandManager::getInstance();
    if (manager == nullptr)
    {
        return 0;
    }

    std::vector<ICommand*> commands = manager->getPossibleCommands(isender);

    constexpr int perPage = 7;
    const int pageCount = static_cast<int>((commands.size() + perPage - 1) / perPage);

    int page = 0;
    if (!args.empty())
    {
        try
        {
            page = parseIntBounded(isender, args[0], 1, pageCount) - 1;
        }
        catch (const CommandException&)
        {
            // Java looks up the command and shows its usage instead.
            const auto& map = manager->getCommands();
            auto it = map.find(args[0]);
            if (it != map.end())
            {
                throw WrongUsageException(it->second->getCommandUsage(isender));
            }
            throw CommandException("commands.generic.notFound");
        }
    }

    const int start = page * perPage;
    const int end = std::min<int>(start + perPage, static_cast<int>(commands.size()));

    isender->sendChatToPlayer(std::string("\247\060") + translate("commands.help.header", { std::to_string(page + 1), std::to_string(pageCount) }));
    for (int i = start; i < end; i++)
    {
        isender->sendChatToPlayer(commands[i]->getCommandUsage(isender));
    }
    if (page == 0 && dynamic_cast<EntityPlayer*>(isender) != nullptr)
    {
        isender->sendChatToPlayer(std::string("\247\141") + translate("commands.help.footer", {}));
    }
    return 1;
}

} // namespace RevisionEngine
