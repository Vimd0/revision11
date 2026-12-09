#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /tell.
class CommandServerMessage : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "tell";
    }

    std::vector<std::string> getCommandAliases() const override
    {
        return { "w", "msg" };
    }

    int getRequiredPermissionLevel() const override
    {
        return 0;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;

    int isUsernameIndex(const std::vector<std::string>& args, int i) const override
    {
        (void)args;
        return i == 0 ? 0 : -1;
    }
};

} // namespace RevisionEngine
