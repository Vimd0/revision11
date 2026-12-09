#pragma once

#include "network/command/CommandBase.h"

#include <string>
#include <vector>

namespace RevisionEngine
{
class ICommandSender;

// Implements /me.
class CommandServerEmote : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "me";
    }

    int getRequiredPermissionLevel() const override
    {
        return 0;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;

    static std::vector<std::string> gatherConnectedPlayerNames();
};

// Implements /say.
class CommandServerSay : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "say";
    }

    int getRequiredPermissionLevel() const override
    {
        return 1;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine
