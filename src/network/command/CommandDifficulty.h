#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /difficulty.
class CommandDifficulty : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "difficulty";
    }

    int getRequiredPermissionLevel() const override
    {
        return 2;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;

protected:
    // Parses peaceful|p|easy|e|normal|n|hard|h|0..3.
    int getDifficultyForName(ICommandSender* isender, const std::string& s) const;
};

} // namespace RevisionEngine
