#include "network/command/CommandServerMessage.h"

#include "network/command/CommandException.h"
#include "network/command/CommandHandler.h"
#include "network/command/PlayerSelector.h"
#include "world/entity/player/EntityPlayer.h"

namespace RevisionEngine
{

std::string CommandServerMessage::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.message.usage");
}

int CommandServerMessage::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() < 2)
    {
        throw WrongUsageException("commands.message.usage");
    }

    EntityPlayer* target = CommandBase::resolvePlayer(isender, args[0]);
    if (target == isender)
    {
        throw CommandException("commands.message.sameTarget");
    }

    // Java resolves @-style selector tokens only for non-player senders;
    // our port has no console sender, so the words stay literal.
    std::string message;
    for (std::size_t i = 1; i < args.size(); ++i)
    {
        if (i > 1)
        {
            message += ' ';
        }
        message += args[i];
    }

    // EnumChatFormatting.GRAY + ITALIC prefixes both sides.
    // Java EnumChatFormatting.GRAY + ITALIC = §7§o.
    target->sendChatToPlayer(std::string("\247\067\247o") + CommandBase::translate("commands.message.display.incoming", { isender->getCommandSenderName(), message }));
    isender->sendChatToPlayer(std::string("\247\067\247o") + CommandBase::translate("commands.message.display.outgoing", { target->username, message }));
    return 1;
}

std::vector<std::string> CommandServerMessage::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    (void)args;
    return {};
}

} // namespace RevisionEngine
