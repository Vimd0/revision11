#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /kick.
class CommandServerKick : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "kick";
    }

    int getRequiredPermissionLevel() const override
    {
        return 3;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine
