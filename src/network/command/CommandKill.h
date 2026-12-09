#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /kill.
class CommandKill : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "kill";
    }

    int getRequiredPermissionLevel() const override
    {
        return 0;
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine
