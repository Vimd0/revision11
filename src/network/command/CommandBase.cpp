#include "network/command/CommandBase.h"

#include "network/command/CommandException.h"
#include "locale/StatCollector.h"
#include "world/entity/player/EntityPlayer.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <stdexcept>

namespace RevisionEngine
{

std::function<void(ICommandSender*, const std::string&, int)> CommandBase::adminNotifier;
std::function<EntityPlayer*(const std::string&)> CommandBase::playerResolver;

int CommandBase::parseInt(ICommandSender* isender, const std::string& s)
{
    (void)isender;
    try
    {
        std::size_t pos = 0;
        int value = std::stoi(s, &pos);
        if (pos != s.size())
        {
            throw std::invalid_argument(s);
        }
        return value;
    }
    catch (...)
    {
        throw CommandException("commands.generic.num.invalid", { s });
    }
}

int CommandBase::parseIntWithMin(ICommandSender* isender, const std::string& s, int minimum)
{
    return parseIntBounded(isender, s, minimum, 2147483647);
}

int CommandBase::parseIntBounded(ICommandSender* isender, const std::string& s, int minimum, int maximum)
{
    int value = parseInt(isender, s);
    if (value < minimum)
    {
        throw CommandException("commands.generic.num.tooSmall", { std::to_string(value), std::to_string(minimum) });
    }
    if (value > maximum)
    {
        throw CommandException("commands.generic.num.tooBig", { std::to_string(value), std::to_string(maximum) });
    }
    return value;
}

double CommandBase::parseDouble(ICommandSender* isender, const std::string& s)
{
    (void)isender;
    try
    {
        std::size_t pos = 0;
        double value = std::stod(s, &pos);
        if (pos != s.size())
        {
            throw std::invalid_argument(s);
        }
        return value;
    }
    catch (...)
    {
        throw CommandException("commands.generic.double.invalid", { s });
    }
}

double CommandBase::parseDoubleBounded(ICommandSender* isender, const std::string& s, double minimum, double maximum)
{
    double value = parseDouble(isender, s);
    if (value < minimum)
    {
        throw CommandException("commands.generic.double.tooSmall", { std::to_string(value), std::to_string(minimum) });
    }
    if (value > maximum)
    {
        throw CommandException("commands.generic.double.tooBig", { std::to_string(value), std::to_string(maximum) });
    }
    return value;
}

std::int64_t CommandBase::parseLong(ICommandSender* isender, const std::string& s)
{
    (void)isender;
    try
    {
        std::size_t pos = 0;
        std::int64_t value = std::stoll(s, &pos);
        if (pos != s.size())
        {
            throw std::invalid_argument(s);
        }
        return value;
    }
    catch (...)
    {
        throw CommandException("commands.generic.num.invalid", { s });
    }
}

bool CommandBase::doesStringStartWith(const std::string& s, const std::string& s1)
{
    if (s1.size() < s.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < s.size(); i++)
    {
        if (std::tolower(static_cast<unsigned char>(s[i])) != std::tolower(static_cast<unsigned char>(s1[i])))
        {
            return false;
        }
    }
    return true;
}

std::vector<std::string> CommandBase::getListOfStringsMatchingLastWord(const std::vector<std::string>& args, const std::vector<std::string>& options)
{
    std::vector<std::string> matched;
    if (args.empty())
    {
        return matched;
    }
    const std::string& last = args.back();
    for (const std::string& option : options)
    {
        if (doesStringStartWith(last, option))
        {
            matched.push_back(option);
        }
    }
    return matched;
}

std::vector<std::string> CommandBase::getListOfStringsMatchingLastWord(const std::vector<std::string>& args, std::initializer_list<const char*> options)
{
    std::vector<std::string> optionStrings;
    optionStrings.reserve(options.size());
    for (const char* option : options)
    {
        optionStrings.emplace_back(option);
    }
    return getListOfStringsMatchingLastWord(args, optionStrings);
}

std::string CommandBase::joinNiceString(const std::vector<std::string>& parts)
{
    std::string joined;
    for (std::size_t i = 0; i < parts.size(); i++)
    {
        if (i > 0)
        {
            joined += i == parts.size() - 1 ? " and " : ", ";
        }
        joined += parts[i];
    }
    return joined;
}

std::string CommandBase::getCommandUsage(ICommandSender* isender) const
{
    // Java 1.5.2: most commands override this with translateString(key).
    (void)isender;
    return "/" + getCommandName();
}

bool CommandBase::canCommandSenderUseCommand(ICommandSender* isender) const
{
    return isender->canCommandSenderUseCommand(getRequiredPermissionLevel(), getCommandName());
}

void CommandBase::setAdminNotifier(std::function<void(ICommandSender*, const std::string&, int)> notifier)
{
    adminNotifier = std::move(notifier);
}

void CommandBase::setPlayerResolver(std::function<EntityPlayer*(const std::string&)> resolver)
{
    playerResolver = std::move(resolver);
}

void CommandBase::notifyAdmins(ICommandSender* isender, const std::string& key, const std::vector<std::string>& formatArgs, int notifyFlags)
{
    const std::string message = translate(key, formatArgs);
    if (adminNotifier)
    {
        adminNotifier(isender, message, notifyFlags);
    }
    if ((notifyFlags & 1) != 1)
    {
        // Java: the sender always receives the plain message unless flags&1.
        isender->sendChatToPlayer(message);
    }
}

std::string CommandBase::translate(const std::string& key, const std::vector<std::string>& formatArgs)
{
    return formatArgs.empty() ? StatCollector::translateToLocal(key) : StatCollector::translateToLocalFormatted(key, formatArgs);
}

EntityPlayer* CommandBase::getSenderAsPlayer(ICommandSender* isender)
{
    EntityPlayer* player = dynamic_cast<EntityPlayer*>(isender);
    if (player == nullptr)
    {
        throw CommandException("commands.generic.player.notFound");
    }
    return player;
}

EntityPlayer* CommandBase::resolvePlayer(ICommandSender* isender, const std::string& name)
{
    (void)isender;
    // Resolver hook is installed by Minecraft at startup; it matches the host
    // player and connected LAN clients by username.
    EntityPlayer* found = playerResolver ? playerResolver(name) : nullptr;
    if (found == nullptr)
    {
        throw CommandException("commands.generic.player.notFound", { name });
    }
    return found;
}

} // namespace RevisionEngine
