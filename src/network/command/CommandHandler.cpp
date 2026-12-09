#include "network/command/CommandHandler.h"

#include "network/command/CommandBase.h"
#include "network/command/CommandException.h"
#include "network/command/ICommand.h"
#include "locale/StatCollector.h"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace RevisionEngine
{

namespace
{

// Java prefixes every dispatcher error with EnumChatFormatting.RED.
constexpr const char* kErrorPrefix = "\247" "c";

} // namespace

int CommandHandler::executeCommand(ICommandSender* isender, const std::string& rawLine)
{
    std::string line = rawLine;
    // Trim.
    const auto first = line.find_first_not_of(" \t\r\n");
    const auto last = line.find_last_not_of(" \t\r\n");
    if (first == std::string::npos)
    {
        return 0;
    }
    line = line.substr(first, last - first + 1);
    if (!line.empty() && line[0] == '/')
    {
        line = line.substr(1);
    }

    std::vector<std::string> allArgs = splitLine(line);
    if (allArgs.empty())
    {
        return 0;
    }

    const std::string name = allArgs[0];
    std::vector<std::string> args = dropFirstString(allArgs);

    auto it = commandMap.find(name);
    ICommand* command = it != commandMap.end() ? it->second : nullptr;

    int executed = 0;
    try
    {
        if (command == nullptr)
        {
            throw CommandException("commands.generic.notFound");
        }

        if (!command->canCommandSenderUseCommand(isender))
        {
            // Java 1.5.2 hardcodes this message rather than translating it.
            isender->sendChatToPlayer(std::string(kErrorPrefix) + "You do not have permission to use this command.");
            return 0;
        }

        // Java resolves @a-style selectors in the username slot; the port has no
        // selectors, so processCommand runs once.
        (void)getUsernameIndex(command, args);
        command->processCommand(isender, args);
        executed = 1;
    }
    catch (const WrongUsageException& e)
    {
        const auto& formatArgs = e.getFormatArgs();
        const std::string usage = formatArgs.empty() ? StatCollector::translateToLocal(e.what()) : StatCollector::translateToLocalFormatted(e.what(), formatArgs);
        isender->sendChatToPlayer(std::string(kErrorPrefix) + StatCollector::translateToLocalFormatted("commands.generic.usage", { usage }));
    }
    catch (const CommandException& e)
    {
        // Translate the message key and apply Java String.format substitutions
        // (%s, %d, %1$s, ...) over the format args.
        const auto& formatArgs = e.getFormatArgs();
        isender->sendChatToPlayer(std::string(kErrorPrefix) + StatCollector::translateToLocalFormatted(e.what(), formatArgs));
    }
    catch (const std::exception& e)
    {
        isender->sendChatToPlayer(std::string(kErrorPrefix) + StatCollector::translateToLocal("commands.generic.exception") + " (" + e.what() + ")");
    }

    return executed;
}

std::vector<std::string> CommandHandler::getPossibleCommands(ICommandSender* isender, const std::string& text)
{
    // Java passes the raw input including the leading '/'; the dispatcher
    // strips it here. A trailing space completes the command's argument options with an empty last word.
    std::string line = text;
    if (!line.empty() && line[0] == '/')
    {
        line = line.substr(1);
    }
    const bool trailingSpace = !line.empty() && line.back() == ' ';

    std::vector<std::string> tokens = splitLine(line);
    if (trailingSpace)
    {
        tokens.push_back("");
    }
    if (tokens.empty())
    {
        tokens.push_back("");
    }
    const std::string& first = tokens[0];

    if (tokens.size() == 1)
    {
        std::vector<std::string> matches;
        for (const auto& entry : commandMap)
        {
            if (CommandBase::doesStringStartWith(first, entry.first) && entry.second->canCommandSenderUseCommand(isender))
            {
                matches.push_back(entry.first);
            }
        }
        std::sort(matches.begin(), matches.end());
        return matches;
    }

    auto it = commandMap.find(first);
    if (it != commandMap.end() && it->second->canCommandSenderUseCommand(isender))
    {
        return it->second->addTabCompletionOptions(isender, dropFirstString(tokens));
    }
    return {};
}

std::vector<ICommand*> CommandHandler::getPossibleCommands(ICommandSender* isender)
{
    std::vector<ICommand*> commands;
    for (const auto& entry : commandMap)
    {
        if (entry.second->canCommandSenderUseCommand(isender))
        {
            commands.push_back(entry.second);
        }
    }
    std::sort(commands.begin(), commands.end(), [](ICommand* a, ICommand* b)
        {
            return a->getCommandName() < b->getCommandName();
        });
    return commands;
}

const std::map<std::string, ICommand*>& CommandHandler::getCommands() const
{
    return commandMap;
}

ICommand* CommandHandler::registerCommand(ICommand* command)
{
    commandMap[command->getCommandName()] = command;
    for (const std::string& alias : command->getCommandAliases())
    {
        auto it = commandMap.find(alias);
        if (it == commandMap.end() || it->second->getCommandName() != alias)
        {
            commandMap[alias] = command;
        }
    }
    return command;
}

std::vector<std::string> CommandHandler::splitLine(const std::string& line)
{
    // Java's String.split(" ") collapses consecutive delimiters; trim() first.
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token)
    {
        tokens.push_back(token);
    }
    return tokens;
}

std::vector<std::string> CommandHandler::dropFirstString(const std::vector<std::string>& strings)
{
    std::vector<std::string> result;
    result.reserve(strings.size() > 0 ? strings.size() - 1 : 0);
    for (std::size_t i = 1; i < strings.size(); i++)
    {
        result.push_back(strings[i]);
    }
    return result;
}

std::string CommandHandler::joinNiceString(const std::vector<std::string>& parts)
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

int CommandHandler::getUsernameIndex(ICommand* command, const std::vector<std::string>& args)
{
    if (command == nullptr)
    {
        return -1;
    }
    for (std::size_t i = 0; i < args.size(); i++)
    {
        if (command->isUsernameIndex(args, static_cast<int>(i)) >= 0)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

} // namespace RevisionEngine
