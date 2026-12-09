#include "network/command/CommandXP.h"

#include "network/command/CommandException.h"
#include "world/entity/player/EntityPlayer.h"

namespace RevisionEngine
{

std::string CommandXP::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.xp.usage");
}

int CommandXP::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.empty())
    {
        throw WrongUsageException("commands.xp.usage");
    }

    std::string amountString = args[0];
    const bool levels = !amountString.empty() && (amountString.back() == 'l' || amountString.back() == 'L');
    if (levels && amountString.size() > 1)
    {
        amountString.pop_back();
    }

    int amount = parseInt(isender, amountString);
    const bool negative = amount < 0;
    if (negative)
    {
        amount = -amount;
    }

    EntityPlayer* player = args.size() > 1 ? CommandBase::resolvePlayer(isender, args[1]) : CommandBase::getSenderAsPlayer(isender);

    if (levels)
    {
        if (negative)
        {
            player->decreaseLevel(amount);
            notifyAdmins(isender, "commands.xp.success.negative.levels", { std::to_string(amount), player->username });
        }
        else
        {
            player->playerLevel += amount;
            notifyAdmins(isender, "commands.xp.success.levels", { std::to_string(amount), player->username });
        }
        return 1;
    }

    if (negative)
    {
        throw WrongUsageException("commands.xp.failure.widthdrawXp");
    }

    player->increaseXP(amount);
    notifyAdmins(isender, "commands.xp.success", { std::to_string(amount), player->username });
    return 1;
}

} // namespace RevisionEngine
