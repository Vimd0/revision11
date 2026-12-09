#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /help.
class CommandHelp : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "help";
    }

    int getRequiredPermissionLevel() const override
    {
        return 0;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;

    std::vector<std::string> getCommandAliases() const override
    {
        return { "?" };
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine
