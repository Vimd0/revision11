#include "network/command/CommandGameRule.h"

#include "client/Minecraft.h"
#include "network/command/CommandException.h"
#include "network/command/GameRules.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"

namespace RevisionEngine
{

static GameRules* getRules()
{
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->theWorld != nullptr && mc->theWorld->getWorldInfo() != nullptr)
    {
        return mc->theWorld->getWorldInfo()->getGameRules();
    }
    return nullptr;
}

std::string CommandGameRule::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.gamerule.usage");
}

int CommandGameRule::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    GameRules* rules = getRules();
    if (rules == nullptr)
    {
        return 0;
    }

    if (args.size() == 2)
    {
        const std::string& rule = args[0];
        const std::string& value = args[1];
        if (rules->hasRule(rule))
        {
            rules->setOrCreateGameRule(rule, value);
            notifyAdmins(isender, "commands.gamerule.success");
        }
        else
        {
            notifyAdmins(isender, "commands.gamerule.norule", { rule });
        }
        return 1;
    }

    if (args.size() == 1)
    {
        const std::string& rule = args[0];
        if (rules->hasRule(rule))
        {
            isender->sendChatToPlayer(rule + " = " + rules->getGameRuleStringValue(rule));
        }
        else
        {
            notifyAdmins(isender, "commands.gamerule.norule", { rule });
        }
        return 1;
    }

    if (args.empty())
    {
        isender->sendChatToPlayer(CommandBase::joinNiceString(rules->getRules()));
        return 1;
    }

    throw WrongUsageException("commands.gamerule.usage");
}

std::vector<std::string> CommandGameRule::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        GameRules* rules = getRules();
        return rules != nullptr ? getListOfStringsMatchingLastWord(args, rules->getRules()) : std::vector<std::string> {};
    }
    if (args.size() == 2)
    {
        return getListOfStringsMatchingLastWord(args, { "true", "false" });
    }
    return {};
}

} // namespace RevisionEngine
