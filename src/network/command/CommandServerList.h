#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /list.
class CommandServerList : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "list";
    }

    int getRequiredPermissionLevel() const override
    {
        return 0;
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine
