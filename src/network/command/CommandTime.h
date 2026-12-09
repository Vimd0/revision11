#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /time.
class CommandTime : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "time";
    }

    int getRequiredPermissionLevel() const override
    {
        return 2;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;

    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;

protected:
    void setTime(ICommandSender* isender, int time);
    void addTime(ICommandSender* isender, int amount);
};

} // namespace RevisionEngine
