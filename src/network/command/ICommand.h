#pragma once

#include "network/command/ICommandSender.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

// Interface for a chat command.
class ICommand
{
public:
    virtual ~ICommand() = default;

    virtual std::string getCommandName() const = 0;
    virtual std::string getCommandUsage(ICommandSender* isender) const = 0;
    virtual std::vector<std::string> getCommandAliases() const { return {}; }

    // args excludes the command name itself.
    virtual int processCommand(ICommandSender* isender, const std::vector<std::string>& args) = 0;

    // Whether isender may run this command.
    virtual bool canCommandSenderUseCommand(ICommandSender* isender) const = 0;

    virtual std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args)
    {
        (void)isender;
        (void)args;
        return {};
    }

    // Index of a username parameter for @-style multi-target execution; -1 if none.
    virtual int isUsernameIndex(const std::vector<std::string>& args, int i) const
    {
        (void)args;
        (void)i;
        return -1;
    }
};

} // namespace RevisionEngine
